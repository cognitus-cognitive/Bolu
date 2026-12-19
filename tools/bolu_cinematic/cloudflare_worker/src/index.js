/**
 * Bolu Cloud AI Worker (Unified Cloudflare Router + Dynamic GCP/Colab GPU Upstream + D1 License Billing)
 *
 * End users only authenticate with X-Bolu-License. Behind the scenes, this worker:
 *   1. Validates license & deducts credits in D1 (recouping costs per customer).
 *   2. Routes video generation to our hidden GCP/Colab GPU upstream when online,
 *      or automatically runs Cloudflare Workers AI (Llama 3.3 + FLUX / Lucid / Img2Img + Aura-2).
 */

const CORS_HEADERS = {
  "Access-Control-Allow-Origin": "*",
  "Access-Control-Allow-Methods": "GET, POST, OPTIONS",
  "Access-Control-Allow-Headers": "Content-Type, Authorization, X-Bolu-License, X-Bolu-Account",
};

const MODELS = {
  director: "@cf/meta/llama-3.3-70b-instruct-fp8-fast",
  voice: "@cf/deepgram/aura-2-en",
  flux: "@cf/black-forest-labs/flux-1-schnell",
  lucid: "@cf/leonardo/lucid-origin",
  img2img: "@cf/black-forest-labs/flux-2-klein-4b",
};

const PRICING = {
  subscription_yearly_cents: 2500, // $25.00 / year
  subscription_yearly_usd: 25.0,
  billing_interval: "yearly",
  min_wallet_topup_cents: 500, // $5.00 minimum per wallet funding payment
  min_wallet_topup_usd: 5.0,
  video_per_second_cents: 90, // $0.90 / second (Cloudflare AI Video)
  video_per_second_usd: 0.9,
  voice_usd: 0.0, // Sunny Voice: FREE
  picture_usd: 0.0, // AI Pictures & Offline Previz: FREE
  director_usd: 0.0, // AI Scene Director (Llama 3.3): FREE
};

const CREDIT_COSTS = {
  direct: 0,
  voice: 0,
  frame: 0,
  cinema_frames_pack: 0,
  video_per_sec_cents: 90,
};

const VOICE_PROFILE_MAP = {
  sunny_narrator: "apollo",
  sunny_warm: "luna",
  sunny_hero: "orion",
  sunny_cinematic: "athena",
};

function jsonResp(payload, status = 200) {
  return new Response(JSON.stringify(payload), {
    status,
    headers: { "Content-Type": "application/json", ...CORS_HEADERS },
  });
}

function getLicenseHeader(request) {
  return (
    request.headers.get("X-Bolu-License") ||
    (request.headers.get("Authorization") || "").replace(/^Bearer\s+/i, "") ||
    ""
  ).trim();
}

function isAdminAuthorized(request, env) {
  const adminSecret = (env.ADMIN_SECRET || "").trim();
  const bearer = (request.headers.get("Authorization") || "").replace(/^Bearer\s+/i, "").trim();
  return Boolean(adminSecret && bearer === adminSecret);
}

function parseQuickKeys(env) {
  const raw = (env.BOLU_LICENSE_KEYS || "").trim();
  if (!raw) return new Set();
  return new Set(raw.split(",").map((s) => s.trim()).filter(Boolean));
}

async function getHiddenGpuUpstream(env) {
  let gpuUrl = (env.GPU_UPSTREAM_URL || "").trim().replace(/\/$/, "");
  let gpuToken = (env.GPU_UPSTREAM_TOKEN || "").trim();
  if (env.DB) {
    try {
      const rows = await env.DB.prepare(
        "SELECT key, value FROM runtime_config WHERE key IN ('gpu_upstream_url', 'gpu_upstream_token')"
      ).all();
      for (const r of rows.results || []) {
        if (r.key === "gpu_upstream_url" && r.value) gpuUrl = String(r.value).trim().replace(/\/$/, "");
        if (r.key === "gpu_upstream_token") gpuToken = String(r.value || "").trim();
      }
    } catch (_) {
      // runtime_config table may not exist on older D1 schemas yet
    }
  }
  return { gpuUrl, gpuToken };
}

async function authorizeAndCharge(request, env, endpoint, modelId, cost) {
  // Open during testing unless REQUIRE_LICENSE="true" is enabled for production billing.
  if (String(env.REQUIRE_LICENSE || "false").toLowerCase() !== "true") {
    return {
      ok: true,
      license: {
        valid: true,
        tier: "testing",
        monthly_credits: 999999,
        used_credits: 0,
        remaining_credits: 999999,
        expires_at: "",
        metered_by: "testing_open",
      },
    };
  }

  const key = getLicenseHeader(request);
  if (!key) {
    return { ok: false, status: 401, error: "Missing X-Bolu-License key." };
  }

  if (env.DB) {
    const row = await env.DB.prepare(
      "SELECT license_key, customer_email, tier, monthly_credits, used_credits, status, expires_at FROM licenses WHERE license_key = ?"
    )
      .bind(key)
      .first();

    if (!row) return { ok: false, status: 401, error: "Invalid Bolu license key." };
    if (row.status !== "active") return { ok: false, status: 403, error: `License is '${row.status}'.` };
    if (row.expires_at && Date.parse(row.expires_at) < Date.now()) {
      return { ok: false, status: 403, error: "License has expired. Please renew your Bolu plan." };
    }

    const remaining = Number(row.monthly_credits) - Number(row.used_credits);
    if (cost > 0 && remaining < cost) {
      return {
        ok: false,
        status: 402,
        error: `Insufficient Bolu credits (${remaining} left, requires ${cost}). Top up your license.`,
      };
    }

    if (cost > 0) {
      const upd = await env.DB.prepare(
        "UPDATE licenses SET used_credits = used_credits + ? WHERE license_key = ? AND (monthly_credits - used_credits) >= ?"
      )
        .bind(cost, key, cost)
        .run();

      if (!upd.meta || upd.meta.changes === 0) {
        return { ok: false, status: 402, error: "Insufficient Bolu credits." };
      }

      await env.DB.prepare(
        "INSERT INTO usage_logs (license_key, endpoint, model_id, credits_cost, created_at) VALUES (?, ?, ?, ?, ?)"
      )
        .bind(key, endpoint, modelId, cost, new Date().toISOString())
        .run();
    }

    const nextUsed = Number(row.used_credits) + cost;
    return {
      ok: true,
      license: {
        valid: true,
        tier: row.tier,
        monthly_credits: Number(row.monthly_credits),
        used_credits: nextUsed,
        remaining_credits: Number(row.monthly_credits) - nextUsed,
        expires_at: row.expires_at || "",
        metered_by: "cloudflare_d1",
      },
    };
  }

  const quickKeys = parseQuickKeys(env);
  if (quickKeys.has(key)) {
    return {
      ok: true,
      license: {
        valid: true,
        tier: "pro",
        monthly_credits: 1000,
        used_credits: 0,
        remaining_credits: 1000,
        expires_at: "",
        metered_by: "worker_secret_list",
      },
    };
  }

  return { ok: false, status: 401, error: "Invalid Bolu license key." };
}

function getWalletAccountId(request, body = null) {
  const hdrAcct = (request.headers.get("X-Bolu-Account") || "").trim().toLowerCase();
  if (hdrAcct) return hdrAcct;
  const bodyEmail = String((body && (body.customer_email || body.email || body.account_id)) || "").trim().toLowerCase();
  if (bodyEmail) return bodyEmail;
  const key = getLicenseHeader(request);
  return key ? key.trim() : "";
}

async function getWalletBalanceCents(env, accountId) {
  if (!env.DB || !accountId) return 0;
  const row = await env.DB.prepare("SELECT balance_cents FROM wallets WHERE account_id = ?").bind(accountId).first();
  return row ? Number(row.balance_cents || 0) : 0;
}

async function creditWalletCents(env, accountId, amountCents, note = "Wallet top-up", orderId = "") {
  if (!env.DB || !accountId || amountCents <= 0) return 0;
  const now = new Date().toISOString();
  await env.DB.prepare(
    "INSERT INTO wallets (account_id, balance_cents, updated_at) VALUES (?, ?, ?) " +
      "ON CONFLICT(account_id) DO UPDATE SET balance_cents = balance_cents + ?, updated_at = excluded.updated_at"
  )
    .bind(accountId, amountCents, now, amountCents)
    .run();
  const nextBal = await getWalletBalanceCents(env, accountId);
  await env.DB.prepare(
    "INSERT INTO wallet_transactions (id, account_id, kind, amount_cents, balance_after_cents, note, order_id, created_at) VALUES (?, ?, 'topup', ?, ?, ?, ?, ?)"
  )
    .bind(crypto.randomUUID(), accountId, amountCents, nextBal, note, orderId, now)
    .run();
  return nextBal;
}

async function debitWalletCents(env, accountId, amountCents, note = "AI Video generation") {
  if (!env.DB || !accountId) return { ok: false, balance_cents: 0 };
  const now = new Date().toISOString();
  const upd = await env.DB.prepare(
    "UPDATE wallets SET balance_cents = balance_cents - ?, updated_at = ? WHERE account_id = ? AND balance_cents >= ?"
  )
    .bind(amountCents, now, accountId, amountCents)
    .run();
  if (!upd.meta || upd.meta.changes === 0) {
    const cur = await getWalletBalanceCents(env, accountId);
    return { ok: false, balance_cents: cur };
  }
  const nextBal = await getWalletBalanceCents(env, accountId);
  await env.DB.prepare(
    "INSERT INTO wallet_transactions (id, account_id, kind, amount_cents, balance_after_cents, note, order_id, created_at) VALUES (?, ?, 'video_charge', ?, ?, ?, '', ?)"
  )
    .bind(crypto.randomUUID(), accountId, -amountCents, nextBal, note, now)
    .run();
  return { ok: true, balance_cents: nextBal };
}

async function authorizeAndChargeVideo(request, env, durationSec, modelId, resolution = "720P", body = null) {
  const safeDur = Math.max(1, Math.min(15, Math.round(Number(durationSec || 5))));
  const costCents = safeDur * PRICING.video_per_second_cents;
  const accountId = getWalletAccountId(request, body);
  const key = getLicenseHeader(request);

  if (!accountId) {
    return {
      ok: false,
      status: 402,
      code: "LOW_CREDIT",
      error: `Your credit is low, fund your wallet. Sign in and fund at least $5.00 to generate paid AI video (${safeDur}s = $${(costCents / 100).toFixed(2)} @ $0.90/sec). Sunny Voice & Pictures remain FREE.`,
    };
  }

  // If production license enforcement is enabled, also verify active $25/yr subscription
  if (String(env.REQUIRE_LICENSE || "false").toLowerCase() === "true" && key && env.DB) {
    const row = await env.DB.prepare(
      "SELECT subscription_status, status, expires_at FROM licenses WHERE license_key = ?"
    )
      .bind(key)
      .first();
    if (!row || row.status !== "active" || row.subscription_status !== "active") {
      return {
        ok: false,
        status: 402,
        code: "SUBSCRIPTION_REQUIRED",
        error: "Active Bolu Pro subscription ($25/year) is required for paid AI Video generation. Sunny Voice & Pictures remain FREE.",
      };
    }
    if (row.expires_at && Date.parse(row.expires_at) < Date.now()) {
      return { ok: false, status: 402, code: "SUBSCRIPTION_EXPIRED", error: "Bolu Pro subscription ($25/year) has expired. Please renew." };
    }
  }

  if (env.DB) {
    const debit = await debitWalletCents(env, accountId, costCents, `${safeDur}s AI Video (${modelId} · ${resolution}) @ $0.90/sec`);
    if (!debit.ok) {
      return {
        ok: false,
        status: 402,
        code: "LOW_CREDIT",
        balance_usd: Number((debit.balance_cents / 100).toFixed(2)),
        required_usd: Number((costCents / 100).toFixed(2)),
        min_topup_usd: PRICING.min_wallet_topup_usd,
        error: `Your credit is low, fund your wallet. (Balance: $${(debit.balance_cents / 100).toFixed(2)}, needed: $${(costCents / 100).toFixed(2)} for ${safeDur}s @ $0.90/sec — minimum funding is $5.00.)`,
      };
    }

    await env.DB.prepare(
      "INSERT INTO video_usage_logs (license_key, duration_sec, cost_cents, model_id, resolution, created_at) VALUES (?, ?, ?, ?, ?, ?)"
    )
      .bind(accountId, safeDur, costCents, modelId, resolution, new Date().toISOString())
      .run();

    return {
      ok: true,
      duration_sec: safeDur,
      cost_cents: costCents,
      cost_usd: Number((costCents / 100).toFixed(2)),
      license: {
        valid: true,
        account_id: accountId,
        video_balance_cents: debit.balance_cents,
        video_balance_usd: Number((debit.balance_cents / 100).toFixed(2)),
      },
    };
  }

  return { ok: false, status: 503, error: "D1 billing database is not bound." };
}

function squareBaseUrl(env) {
  return String(env.SQUARE_ENV || "sandbox").toLowerCase() === "production"
    ? "https://connect.squareup.com"
    : "https://connect.squareupsandbox.com";
}

function squareHeaders(env) {
  return {
    Authorization: `Bearer ${String(env.SQUARE_ACCESS_TOKEN || "").trim()}`,
    "Square-Version": "2025-10-16",
    "Content-Type": "application/json",
    Accept: "application/json",
  };
}

async function resolveSquareLocationId(env) {
  const configured = String(env.SQUARE_LOCATION_ID || "").trim();
  if (configured) return configured;
  const res = await fetch(`${squareBaseUrl(env)}/v2/locations`, { headers: squareHeaders(env) });
  if (!res.ok) return "";
  const data = await res.json().catch(() => ({}));
  const active = (data.locations || []).find((l) => l.status === "ACTIVE") || (data.locations || [])[0];
  return active ? String(active.id || "") : "";
}

async function verifySquareSignature(request, rawBody, env) {
  const sigKey = String(env.SQUARE_WEBHOOK_SIGNATURE_KEY || "").trim();
  if (!sigKey) return true; // Optional in sandbox until webhook signature key is configured
  const headerSig = request.headers.get("x-square-hmacsha256-signature") || "";
  if (!headerSig) return false;
  const enc = new TextEncoder();
  const key = await crypto.subtle.importKey("raw", enc.encode(sigKey), { name: "HMAC", hash: "SHA-256" }, false, ["sign"]);
  const sigBuf = await crypto.subtle.sign("HMAC", key, enc.encode(request.url + rawBody));
  const expected = btoa(String.fromCharCode(...new Uint8Array(sigBuf)));
  return expected === headerSig;
}

async function fulfillSquareOrderInD1(env, orderId) {
  if (!env.DB || !orderId) return { fulfilled: false, reason: "missing_db_or_order" };
  const row = await env.DB.prepare(
    "SELECT order_id, kind, license_key, customer_email, amount_cents, status FROM payment_orders WHERE order_id = ?"
  )
    .bind(orderId)
    .first();
  if (!row) return { fulfilled: false, reason: "order_not_found" };
  if (row.status === "fulfilled") {
    return { fulfilled: true, already_fulfilled: true, license_key: row.license_key, kind: row.kind, amount_cents: Number(row.amount_cents) };
  }

  const now = new Date().toISOString();
  const upd = await env.DB.prepare(
    "UPDATE payment_orders SET status = 'fulfilling' WHERE order_id = ? AND status = 'pending'"
  )
    .bind(orderId)
    .run();
  if (!upd.meta || upd.meta.changes === 0) {
    const latest = await env.DB.prepare("SELECT license_key, status FROM payment_orders WHERE order_id = ?").bind(orderId).first();
    return { fulfilled: latest?.status === "fulfilled", already_fulfilled: true, license_key: latest?.license_key || row.license_key };
  }

  if (row.kind === "topup") {
    const acctId = (row.customer_email || row.license_key || "").trim().toLowerCase();
    const newBal = await creditWalletCents(env, acctId, Number(row.amount_cents), `Square Wallet Top-Up ($${(Number(row.amount_cents) / 100).toFixed(2)})`, orderId);
    if (row.license_key && row.license_key.toLowerCase() !== acctId) {
      await env.DB.prepare(
        "INSERT INTO licenses (license_key, customer_email, tier, plan_price_cents, subscription_status, video_balance_cents, status, created_at) " +
          "VALUES (?, ?, 'pro', 2500, 'active', ?, 'active', ?) " +
          "ON CONFLICT(license_key) DO UPDATE SET video_balance_cents = video_balance_cents + ?"
      )
        .bind(row.license_key, row.customer_email, Number(row.amount_cents), now, Number(row.amount_cents))
        .run();
    }
    await env.DB.prepare(
      "UPDATE payment_orders SET status = 'fulfilled', fulfilled_at = ? WHERE order_id = ?"
    )
      .bind(now, orderId)
      .run();
    return {
      fulfilled: true,
      already_fulfilled: false,
      account_id: acctId,
      license_key: row.license_key,
      kind: row.kind,
      amount_cents: Number(row.amount_cents),
      amount_usd: Number((Number(row.amount_cents) / 100).toFixed(2)),
      wallet_balance_cents: newBal,
      wallet_balance_usd: Number((newBal / 100).toFixed(2)),
    };
  } else {
    let finalKey = row.license_key;
    let keygenId = "";
    let nextYear = new Date(Date.now() + 365 * 86400 * 1000).toISOString();
    const kg = await keygenIssueLicense(env, row.customer_email, row.customer_email || "Bolu Pro User");
    if (kg && kg.license_key) {
      finalKey = kg.license_key;
      keygenId = kg.keygen_license_id;
      if (kg.expiry) nextYear = kg.expiry;
    }
    await env.DB.prepare(
      "INSERT INTO licenses (license_key, customer_email, tier, plan_price_cents, subscription_status, video_balance_cents, status, expires_at, created_at) " +
        "VALUES (?, ?, 'pro', 2500, 'active', 0, 'active', ?, ?) " +
        "ON CONFLICT(license_key) DO UPDATE SET subscription_status='active', status='active', expires_at=excluded.expires_at"
    )
      .bind(finalKey, row.customer_email, nextYear, now)
      .run();
    if (row.customer_email) {
      await env.DB.prepare(
        "UPDATE users SET license_key = ?, keygen_license_id = ?, updated_at = ? WHERE LOWER(email) = LOWER(?)"
      )
        .bind(finalKey, keygenId, now, row.customer_email.trim())
        .run();
    }
    await env.DB.prepare(
      "UPDATE payment_orders SET status = 'fulfilled', license_key = ?, fulfilled_at = ? WHERE order_id = ?"
    )
      .bind(finalKey, now, orderId)
      .run();
    row.license_key = finalKey;
  }

  return {
    fulfilled: true,
    already_fulfilled: false,
    license_key: row.license_key,
    kind: row.kind,
    amount_cents: Number(row.amount_cents),
    amount_usd: Number((Number(row.amount_cents) / 100).toFixed(2)),
  };
}

function keygenConfigured(env) {
  return Boolean(
    String(env.KEYGEN_ACCOUNT_ID || "").trim() &&
      String(env.KEYGEN_API_TOKEN || "").trim() &&
      !String(env.KEYGEN_API_TOKEN || "").trim().match(/^[0-9a-f-]{36}$/i)
  );
}

function keygenHeaders(env) {
  const h = {
    Authorization: `Bearer ${String(env.KEYGEN_API_TOKEN || "").trim()}`,
    "Content-Type": "application/vnd.api+json",
    Accept: "application/vnd.api+json",
    "Keygen-Version": "1.8",
  };
  const kgEnv = String(env.KEYGEN_ENVIRONMENT || "").trim();
  if (kgEnv) h["Keygen-Environment"] = kgEnv;
  return h;
}

function keygenBaseUrl(env) {
  return `https://api.keygen.sh/v1/accounts/${String(env.KEYGEN_ACCOUNT_ID || "").trim()}`;
}

async function keygenIssueLicense(env, email, name = "") {
  if (!keygenConfigured(env) || !String(env.KEYGEN_POLICY_ID || "").trim()) return null;
  const res = await fetch(`${keygenBaseUrl(env)}/licenses`, {
    method: "POST",
    headers: keygenHeaders(env),
    body: JSON.stringify({
      data: {
        type: "licenses",
        attributes: {
          name: name || email || "Bolu Pro Yearly",
          metadata: { email, plan: "bolu_pro_yearly_25" },
        },
        relationships: {
          policy: {
            data: { type: "policies", id: String(env.KEYGEN_POLICY_ID).trim() },
          },
        },
      },
    }),
  });
  const json = await res.json().catch(() => ({}));
  if (!res.ok || !json?.data?.attributes?.key) return null;
  return {
    keygen_license_id: String(json.data.id || ""),
    license_key: String(json.data.attributes.key),
    expiry: String(json.data.attributes.expiry || ""),
  };
}

async function keygenValidateLicense(env, licenseKey, fingerprint = "") {
  if (!keygenConfigured(env)) return null;
  const meta = { key: licenseKey };
  if (fingerprint) meta.scope = { fingerprint };
  const hdrs = {
    "Content-Type": "application/vnd.api+json",
    Accept: "application/vnd.api+json",
    "Keygen-Version": "1.8",
  };
  const kgEnv = String(env.KEYGEN_ENVIRONMENT || "").trim();
  if (kgEnv) hdrs["Keygen-Environment"] = kgEnv;
  const res = await fetch(`${keygenBaseUrl(env)}/licenses/actions/validate-key`, {
    method: "POST",
    headers: hdrs,
    body: JSON.stringify({ meta }),
  });
  const json = await res.json().catch(() => ({}));
  return {
    ok: res.ok,
    valid: Boolean(json?.meta?.valid),
    code: String(json?.meta?.code || ""),
    detail: String(json?.meta?.detail || ""),
    keygen_license_id: String(json?.data?.id || ""),
    expiry: String(json?.data?.attributes?.expiry || ""),
  };
}

async function keygenActivateMachine(env, keygenLicenseId, licenseKey, fingerprint, hostname = "", platform = "") {
  if (!keygenConfigured(env) || !keygenLicenseId || !licenseKey || !fingerprint) return null;
  const hdrs = {
    Authorization: `License ${licenseKey}`,
    "Content-Type": "application/vnd.api+json",
    Accept: "application/vnd.api+json",
    "Keygen-Version": "1.8",
  };
  const kgEnv = String(env.KEYGEN_ENVIRONMENT || "").trim();
  if (kgEnv) hdrs["Keygen-Environment"] = kgEnv;
  const res = await fetch(`${keygenBaseUrl(env)}/machines`, {
    method: "POST",
    headers: hdrs,
    body: JSON.stringify({
      data: {
        type: "machines",
        attributes: {
          fingerprint,
          name: hostname || "Bolu Workstation",
          platform: platform || "desktop",
        },
        relationships: {
          license: { data: { type: "licenses", id: keygenLicenseId } },
        },
      },
    }),
  });
  const json = await res.json().catch(() => ({}));
  if (!res.ok) {
    return { ok: false, error: json?.errors?.[0]?.detail || "Keygen machine activation failed" };
  }
  return { ok: true, keygen_machine_id: String(json?.data?.id || "") };
}

async function hashPassword(password) {
  const saltBytes = new Uint8Array(16);
  crypto.getRandomValues(saltBytes);
  const saltHex = Array.from(saltBytes, (b) => b.toString(16).padStart(2, "0")).join("");
  const keyMat = await crypto.subtle.importKey("raw", new TextEncoder().encode(password), "PBKDF2", false, ["deriveBits"]);
  const bits = await crypto.subtle.deriveBits({ name: "PBKDF2", salt: saltBytes, iterations: 100000, hash: "SHA-256" }, keyMat, 256);
  const hashHex = Array.from(new Uint8Array(bits), (b) => b.toString(16).padStart(2, "0")).join("");
  return `${saltHex}:${hashHex}`;
}

async function verifyPassword(password, stored) {
  const [saltHex, expectedHex] = String(stored || "").split(":");
  if (!saltHex || !expectedHex) return false;
  const saltBytes = new Uint8Array(saltHex.match(/.{2}/g).map((h) => parseInt(h, 16)));
  const keyMat = await crypto.subtle.importKey("raw", new TextEncoder().encode(password), "PBKDF2", false, ["deriveBits"]);
  const bits = await crypto.subtle.deriveBits({ name: "PBKDF2", salt: saltBytes, iterations: 100000, hash: "SHA-256" }, keyMat, 256);
  const hashHex = Array.from(new Uint8Array(bits), (b) => b.toString(16).padStart(2, "0")).join("");
  return hashHex === expectedHex;
}

function isValidEmail(email) {
  const s = String(email || "").trim().toLowerCase();
  if (s.length < 5 || s.length > 254 || s.includes("..")) return false;
  return /^[a-z0-9.!#$%&'*+/=?^_`{|}~-]+@[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?(?:\.[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?)+$/.test(s) && s.split(".").pop().length >= 2;
}

function generateResetCode() {
  const arr = new Uint32Array(1);
  crypto.getRandomValues(arr);
  return String(100000 + (arr[0] % 900000));
}

function generateLicenseCode(tier) {
  const bytes = new Uint8Array(10);
  crypto.getRandomValues(bytes);
  const hex = Array.from(bytes, (b) => b.toString(16).padStart(2, "0").toUpperCase()).join("");
  return `BOLU-${tier.toUpperCase()}-${hex.slice(0, 6)}-${hex.slice(6, 12)}-${hex.slice(12, 18)}`;
}

async function aiResultToBase64(aiResult) {
  let bytes;
  if (aiResult instanceof Response) {
    bytes = new Uint8Array(await aiResult.arrayBuffer());
  } else if (aiResult instanceof ReadableStream) {
    bytes = new Uint8Array(await new Response(aiResult).arrayBuffer());
  } else if (aiResult instanceof ArrayBuffer) {
    bytes = new Uint8Array(aiResult);
  } else if (aiResult instanceof Uint8Array) {
    bytes = aiResult;
  } else if (aiResult && typeof aiResult === "object" && aiResult.image) {
    return aiResult.image;
  } else {
    throw new Error("Unexpected AI image output format");
  }
  let bin = "";
  const chunk = 0x8000;
  for (let i = 0; i < bytes.length; i += chunk) {
    bin += String.fromCharCode.apply(null, bytes.subarray(i, i + chunk));
  }
  return btoa(bin);
}

async function normalizeBinaryResponse(aiResult, contentTypeFallback) {
  if (aiResult instanceof Response) {
    return new Response(aiResult.body, {
      status: aiResult.status || 200,
      headers: {
        "Content-Type": aiResult.headers.get("Content-Type") || contentTypeFallback,
        ...CORS_HEADERS,
      },
    });
  }
  if (aiResult instanceof ReadableStream) {
    return new Response(aiResult, { headers: { "Content-Type": contentTypeFallback, ...CORS_HEADERS } });
  }
  if (aiResult instanceof Uint8Array || aiResult instanceof ArrayBuffer) {
    return new Response(aiResult, { headers: { "Content-Type": contentTypeFallback, ...CORS_HEADERS } });
  }
  if (aiResult && typeof aiResult === "object" && aiResult.image) {
    const raw = Uint8Array.from(atob(aiResult.image), (c) => c.charCodeAt(0));
    return new Response(raw, { headers: { "Content-Type": contentTypeFallback, ...CORS_HEADERS } });
  }
  return jsonResp(aiResult);
}

const AURA_SPEAKERS = new Set([
  "amalthea", "andromeda", "apollo", "arcas", "aries", "asteria", "athena",
  "atlas", "aurora", "callista", "cora", "cordelia", "delia", "draco",
  "electra", "harmonia", "helena", "hera", "hermes", "hyperion", "iris",
  "janus", "juno", "jupiter", "luna", "mars", "minerva", "neptune",
  "odysseus", "ophelia", "orion", "orpheus", "pandora", "phoebe", "pluto",
  "saturn", "thalia", "theia", "vesta", "zeus",
]);

function aspectDimensions(aspectRatio) {
  switch (String(aspectRatio || "16:9")) {
    case "9:16":
      return [576, 1024];
    case "1:1":
      return [768, 768];
    case "21:9":
      return [1024, 448];
    default:
      return [1024, 576];
  }
}

function decodeSingleImageBytes(item) {
  if (Array.isArray(item) && item.length > 0) {
    return new Uint8Array(item);
  }
  if (typeof item === "string" && item.trim()) {
    const rawB64 = item.split(",").pop().trim();
    if (rawB64) {
      return Uint8Array.from(atob(rawB64), (c) => c.charCodeAt(0));
    }
  }
  return null;
}

function decodeReferenceImageBytes(imageBytes, framesB64) {
  return (
    decodeSingleImageBytes(imageBytes) ||
    (Array.isArray(framesB64) && framesB64.length > 0 ? decodeSingleImageBytes(framesB64[0]) : null)
  );
}

async function runImageModel(env, style, prompt, imageBytes, framesB64, anchorB64 = null, width = 1024, height = 576) {
  if (style === "img2img") {
    const form = new FormData();
    form.append("prompt", prompt);
    form.append("width", String(width));
    form.append("height", String(height));
    const refBytes = decodeReferenceImageBytes(imageBytes, framesB64);
    if (refBytes && refBytes.length > 0) {
      form.append("input_image_0", new Blob([refBytes], { type: "image/png" }), "pose_or_sketch.png");
    }
    const anchorBytes = decodeSingleImageBytes(anchorB64);
    if (anchorBytes && anchorBytes.length > 0) {
      form.append("input_image_1", new Blob([anchorBytes], { type: "image/png" }), "anchor.png");
    }
    const formResp = new Response(form);
    return await env.AI.run(MODELS.img2img, {
      multipart: {
        body: formResp.body,
        contentType: formResp.headers.get("content-type"),
      },
    });
  }
  if (style === "lucid") {
    return await env.AI.run(MODELS.lucid, { prompt });
  }
  return await env.AI.run(MODELS.flux, { prompt, steps: 4 });
}

async function runSunnyDirection(env, prompt, inputKind, frameCount) {
  if (!env.AI) return prompt;
  try {
    const res = await env.AI.run(MODELS.director, {
      messages: [
        {
          role: "system",
          content:
            "You are Sunny, Bolu Engine's film director. Rewrite the user's shot idea into 2 vivid visual sentences specifying camera motion, lighting, lens look, and natural human performance.",
        },
        {
          role: "user",
          content: `Input source: ${inputKind} (${frameCount} frame(s)). Shot idea: ${prompt}`,
        },
      ],
      max_tokens: 140,
    });
    return (res && (res.response || res.result || "")).trim() || prompt;
  } catch (_) {
    return prompt;
  }
}

export default {
  async fetch(request, env) {
    if (request.method === "OPTIONS") {
      return new Response(null, { status: 204, headers: CORS_HEADERS });
    }

    const url = new URL(request.url);
    const path = url.pathname;

    try {
      if (request.method === "GET" && path === "/health") {
        const { gpuUrl } = await getHiddenGpuUpstream(env);
        return jsonResp({
          status: "ok",
          worker: "bolu-cinematic-worker",
          ai_bound: Boolean(env.AI),
          d1_metering: Boolean(env.DB),
          keygen_configured: keygenConfigured(env),
          square_configured: Boolean(env.SQUARE_ACCESS_TOKEN),
          gpu_upstream_active: Boolean(gpuUrl),
          video_gateway_active: Boolean(env.CF_VIDEO_MODEL),
          video_model: env.CF_VIDEO_MODEL || null,
          require_license: String(env.REQUIRE_LICENSE || "false").toLowerCase() === "true",
          pricing: PRICING,
          credit_costs: CREDIT_COSTS,
        });
      }

      // --- Public Pricing, In-App Wallet Balance & Square Checkout ---
      if (request.method === "GET" && path === "/v1/wallet/balance") {
        const acctId = getWalletAccountId(request);
        const balCents = acctId ? await getWalletBalanceCents(env, acctId) : 0;
        let txs = [];
        if (env.DB && acctId) {
          const rows = await env.DB.prepare(
            "SELECT kind, amount_cents, balance_after_cents, note, order_id, created_at FROM wallet_transactions WHERE account_id = ? ORDER BY created_at DESC LIMIT 20"
          )
            .bind(acctId)
            .all();
          txs = rows.results || [];
        }
        return jsonResp({
          ok: true,
          account_id: acctId,
          balance_cents: balCents,
          balance_usd: Number((balCents / 100).toFixed(2)),
          min_topup_usd: PRICING.min_wallet_topup_usd,
          video_per_second_usd: PRICING.video_per_second_usd,
          transactions: txs,
        });
      }

      if (request.method === "GET" && path === "/v1/billing/pricing") {
        return jsonResp({
          plan_name: "Bolu Pro Cinematic",
          payment_provider: "square",
          square_env: String(env.SQUARE_ENV || "sandbox").toLowerCase(),
          square_configured: Boolean(env.SQUARE_ACCESS_TOKEN),
          billing_interval: PRICING.billing_interval,
          subscription_yearly_usd: PRICING.subscription_yearly_usd,
          min_wallet_topup_usd: PRICING.min_wallet_topup_usd,
          video_per_second_usd: PRICING.video_per_second_usd,
          voice_usd: PRICING.voice_usd,
          picture_usd: PRICING.picture_usd,
          director_usd: PRICING.director_usd,
          free_features: ["Sunny 24kHz Voice Synthesis", "AI Pictures & Offline Concept Art (FLUX)", "AI Scene Director (Llama 3.3)", "3D Stage & 2D Sketch Board"],
          paid_features: ["Cloudflare AI Video & Game Cutscene Generation ($0.90/sec from in-app wallet, min $5.00 top-up)"],
          testing_open: String(env.REQUIRE_LICENSE || "false").toLowerCase() !== "true",
        });
      }

      if (request.method === "GET" && path === "/v1/billing/status") {
        const key = getLicenseHeader(request);
        const testingOpen = String(env.REQUIRE_LICENSE || "false").toLowerCase() !== "true";
        if (!key) {
          return jsonResp({
            subscription_status: testingOpen ? "testing_open" : "inactive",
            billing_interval: PRICING.billing_interval,
            subscription_yearly_usd: PRICING.subscription_yearly_usd,
            video_per_second_usd: PRICING.video_per_second_usd,
            video_balance_usd: testingOpen ? 9999.99 : 0.0,
            voice_free: true,
            pictures_free: true,
            testing_open: testingOpen,
          });
        }
        if (env.DB) {
          const row = await env.DB.prepare(
            "SELECT license_key, customer_email, tier, subscription_status, video_balance_cents, status, expires_at FROM licenses WHERE license_key = ?"
          )
            .bind(key)
            .first();
          if (!row) return jsonResp({ error: "Invalid Bolu license key." }, 401);
          const logs = await env.DB.prepare(
            "SELECT duration_sec, cost_cents, model_id, resolution, created_at FROM video_usage_logs WHERE license_key = ? ORDER BY id DESC LIMIT 10"
          )
            .bind(key)
            .all();
          return jsonResp({
            license_key: row.license_key,
            customer_email: row.customer_email,
            tier: row.tier,
            subscription_status: row.subscription_status,
            billing_interval: PRICING.billing_interval,
            subscription_yearly_usd: PRICING.subscription_yearly_usd,
            video_per_second_usd: PRICING.video_per_second_usd,
            video_balance_cents: Number(row.video_balance_cents || 0),
            video_balance_usd: Number((Number(row.video_balance_cents || 0) / 100).toFixed(2)),
            voice_free: true,
            pictures_free: true,
            recent_video_usage: logs.results || [],
          });
        }
        return jsonResp({ subscription_status: testingOpen ? "testing_open" : "inactive", video_balance_usd: 0.0 });
      }

      if (request.method === "POST" && path === "/v1/billing/checkout") {
        const body = await request.json().catch(() => ({}));
        const kind = String(body.kind || "subscription").toLowerCase(); // "subscription" ($25/year) | "topup" (min $5.00 wallet funding)
        const email = String(body.customer_email || body.email || request.headers.get("X-Bolu-Account") || "").trim().toLowerCase();
        const licenseKey = getLicenseHeader(request) || String(body.license_key || "").trim() || generateLicenseCode("pro");
        const redirectUrl = String(body.redirect_url || body.success_url || "https://bolu.grrn.ng/v1/billing/pricing");

        if (!env.SQUARE_ACCESS_TOKEN) {
          return jsonResp({
            ok: false,
            payment_provider: "square",
            square_configured: false,
            pricing: PRICING,
            message: "Set SQUARE_ACCESS_TOKEN via `wrangler secret put SQUARE_ACCESS_TOKEN` to activate Square Checkout.",
          }, 501);
        }

        const locationId = await resolveSquareLocationId(env);
        if (!locationId) {
          return jsonResp({ ok: false, error: "Could not resolve an active Square Location ID." }, 500);
        }

        const isTopup = kind === "topup";
        let amountCents = PRICING.subscription_yearly_cents;
        let itemName = "Bolu Pro Cinematic Subscription ($25/year)";
        if (isTopup) {
          if (body.amount_usd !== undefined && body.amount_usd !== null && body.amount_usd !== "") {
            amountCents = Math.round(Number(body.amount_usd) * 100);
          } else {
            const seconds = Math.round(Number(body.seconds || 10));
            amountCents = seconds * PRICING.video_per_second_cents;
          }
          if (!Number.isFinite(amountCents) || amountCents < PRICING.min_wallet_topup_cents) {
            return jsonResp(
              {
                ok: false,
                code: "MIN_TOPUP_REQUIRED",
                min_topup_usd: PRICING.min_wallet_topup_usd,
                error: "Minimum wallet funding amount is $5.00 per payment.",
              },
              400
            );
          }
          itemName = `Bolu In-App Wallet Funding ($${(amountCents / 100).toFixed(2)} · $0.90/sec AI Video)`;
        }

        const payload = {
          idempotency_key: crypto.randomUUID(),
          quick_pay: {
            name: itemName,
            price_money: {
              amount: amountCents,
              currency: "USD",
            },
            location_id: locationId,
          },
          checkout_options: {
            redirect_url: redirectUrl,
            ask_for_shipping_address: false,
          },
          payment_note: `bolu:kind=${isTopup ? "topup" : "subscription"};key=${licenseKey}`,
          ...(email ? { pre_populated_data: { buyer_email: email } } : {}),
        };

        const sqRes = await fetch(`${squareBaseUrl(env)}/v2/online-checkout/payment-links`, {
          method: "POST",
          headers: squareHeaders(env),
          body: JSON.stringify(payload),
        });
        const sqJson = await sqRes.json().catch(() => ({}));
        if (!sqRes.ok) {
          const errDetail = sqJson?.errors?.[0]?.detail || JSON.stringify(sqJson).slice(0, 300);
          return jsonResp({ ok: false, provider: "square", error: errDetail }, sqRes.status);
        }

        const linkObj = sqJson.payment_link || {};
        const orderId = String(linkObj.order_id || "");
        const paymentLinkId = String(linkObj.id || "");
        const checkoutUrl = String(linkObj.url || linkObj.long_url || "");
        const now = new Date().toISOString();

        if (env.DB && orderId) {
          await env.DB.prepare(
            "INSERT INTO payment_orders (order_id, payment_link_id, provider, kind, license_key, customer_email, amount_cents, status, created_at) " +
              "VALUES (?, ?, 'square', ?, ?, ?, ?, 'pending', ?) ON CONFLICT(order_id) DO NOTHING"
          )
            .bind(orderId, paymentLinkId, isTopup ? "topup" : "subscription", licenseKey, email, amountCents, now)
            .run();
        }

        const originUrl = new URL(request.url).origin;
        const payUrl = `${originUrl}/v1/billing/pay?order_id=${encodeURIComponent(orderId)}`;

        return jsonResp({
          ok: true,
          provider: "square",
          square_env: String(env.SQUARE_ENV || "sandbox").toLowerCase(),
          application_id: String(env.SQUARE_APPLICATION_ID || "").trim(),
          location_id: locationId,
          kind: isTopup ? "topup" : "subscription",
          pay_url: payUrl,
          checkout_url: checkoutUrl || payUrl,
          payment_link_id: paymentLinkId,
          order_id: orderId,
          amount_cents: amountCents,
          amount_usd: Number((amountCents / 100).toFixed(2)),
          license_key: licenseKey,
        });
      }

      // --- Embedded Square Web Payments SDK Overlay Page (opened from Bólú Desktop) ---
      if (request.method === "GET" && path === "/v1/billing/pay") {
        const orderId = String(url.searchParams.get("order_id") || "").trim();
        if (!orderId || !env.DB) {
          return new Response("Missing or invalid order_id.", { status: 400, headers: { "Content-Type": "text/plain" } });
        }
        const row = await env.DB.prepare(
          "SELECT order_id, kind, customer_email, amount_cents, status FROM payment_orders WHERE order_id = ?"
        )
          .bind(orderId)
          .first();
        if (!row) {
          return new Response("Payment order not found.", { status: 404, headers: { "Content-Type": "text/plain" } });
        }
        const isProd = String(env.SQUARE_ENV || "sandbox").toLowerCase() === "production";
        const sdkUrl = isProd
          ? "https://web.squarecdn.com/v1/square.js"
          : "https://sandbox.web.squarecdn.com/v1/square.js";
        const appId = String(env.SQUARE_APPLICATION_ID || "").trim();
        const locId = await resolveSquareLocationId(env);
        const amtStr = `$${(Number(row.amount_cents) / 100).toFixed(2)}`;
        const title =
          row.kind === "topup"
            ? `Load Bólú Video Wallet (${amtStr})`
            : `Bólú Pro 1-Year License (${amtStr}/year)`;

        const html = `<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width,initial-scale=1" />
<title>${title}</title>
<script src="${sdkUrl}"></script>
<style>
  body { margin:0; font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif; background:#141418; color:#f3f4f6; display:flex; align-items:center; justify-content:center; min-height:100vh; }
  .card { width:420px; max-width:92vw; background:#1e1e24; border:1px solid #353542; border-radius:14px; padding:26px; box-shadow:0 20px 50px rgba(0,0,0,0.6); }
  .brand { color:#f2c759; font-weight:700; font-size:18px; letter-spacing:0.3px; margin-bottom:4px; }
  .sub { color:#a1a1aa; font-size:13px; margin-bottom:18px; }
  .price { font-size:26px; font-weight:700; color:#ffffff; margin-bottom:18px; }
  #card-container { min-height:96px; margin-bottom:14px; }
  button { width:100%; padding:13px; border:none; border-radius:10px; background:#f2c759; color:#141418; font-weight:700; font-size:15px; cursor:pointer; }
  button:disabled { opacity:0.5; cursor:not-allowed; }
  #status { margin-top:14px; font-size:13px; color:#a1a1aa; min-height:20px; }
  .ok { color:#4ade80 !important; font-weight:600; }
  .err { color:#f87171 !important; }
  .badge { display:inline-block; background:#27272f; color:#f2c759; border:1px solid #3f3f4d; border-radius:6px; font-size:11px; padding:3px 8px; margin-bottom:10px; }
</style>
</head>
<body>
<div class="card">
  <div class="badge">SQUARE SECURE CHECKOUT${isProd ? "" : " (SANDBOX)"}</div>
  <div class="brand">Bólú Engine v0.0.1</div>
  <div class="sub">${title} &middot; ${row.customer_email || "Account"}</div>
  <div class="price">${amtStr} USD</div>
  <div id="card-container"></div>
  <button id="pay-btn">Pay ${amtStr} with Square</button>
  <div id="status">${row.status === "fulfilled" ? "Already paid! Returning to Bólú Desktop..." : "Enter your card details above."}</div>
</div>
<script>
(async () => {
  const statusEl = document.getElementById("status");
  const btn = document.getElementById("pay-btn");
  if ("${row.status}" === "fulfilled") {
    statusEl.className = "ok";
    btn.disabled = true;
    return;
  }
  if (!window.Square) {
    statusEl.className = "err";
    statusEl.textContent = "Square Web Payments SDK failed to load.";
    btn.disabled = true;
    return;
  }
  try {
    const payments = window.Square.payments(${JSON.stringify(appId)}, ${JSON.stringify(locId)});
    const card = await payments.card();
    await card.attach("#card-container");
    btn.addEventListener("click", async () => {
      btn.disabled = true;
      statusEl.className = "";
      statusEl.textContent = "Processing payment with Square...";
      try {
        const tokenResult = await card.tokenize();
        if (tokenResult.status !== "OK") {
          throw new Error((tokenResult.errors && tokenResult.errors[0] && tokenResult.errors[0].message) || "Card tokenization failed.");
        }
        const res = await fetch("/v1/billing/charge", {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ order_id: ${JSON.stringify(orderId)}, source_id: tokenResult.token })
        });
        const data = await res.json();
        if (!res.ok || !data.ok) {
          throw new Error(data.error || "Square payment failed.");
        }
        statusEl.className = "ok";
        statusEl.textContent = data.kind === "topup"
          ? "Wallet funded! Returning to Bólú Desktop..."
          : "Payment confirmed & 1-Year License registered! Returning to Bólú Desktop...";
        setTimeout(() => { window.close(); }, 1800);
      } catch (e) {
        statusEl.className = "err";
        statusEl.textContent = e.message || String(e);
        btn.disabled = false;
      }
    });
  } catch (e) {
    statusEl.className = "err";
    statusEl.textContent = "Square init error: " + (e.message || e);
    btn.disabled = true;
  }
})();
</script>
</body>
</html>`;
        return new Response(html, {
          status: 200,
          headers: { "Content-Type": "text/html; charset=utf-8", ...CORS_HEADERS },
        });
      }

      // --- Square Web Payments SDK Charge Endpoint (auto-mints Keygen 1-Year License or credits wallet) ---
      if (request.method === "POST" && path === "/v1/billing/charge") {
        if (!env.SQUARE_ACCESS_TOKEN || !env.DB) {
          return jsonResp({ ok: false, error: "Square or D1 is not configured." }, 501);
        }
        const body = await request.json().catch(() => ({}));
        const orderId = String(body.order_id || "").trim();
        const sourceId = String(body.source_id || "").trim();
        if (!orderId || !sourceId) {
          return jsonResp({ ok: false, error: "order_id and source_id are required." }, 400);
        }
        const row = await env.DB.prepare(
          "SELECT order_id, kind, license_key, customer_email, amount_cents, status FROM payment_orders WHERE order_id = ?"
        )
          .bind(orderId)
          .first();
        if (!row) return jsonResp({ ok: false, error: "Order not found." }, 404);
        if (row.status === "fulfilled") {
          const bal = row.customer_email ? await getWalletBalanceCents(env, row.customer_email) : 0;
          return jsonResp({
            ok: true,
            paid: true,
            already_fulfilled: true,
            order_id: orderId,
            kind: row.kind,
            license_key: row.license_key,
            wallet_balance_usd: Number((bal / 100).toFixed(2)),
          });
        }
        const locId = await resolveSquareLocationId(env);
        const payRes = await fetch(`${squareBaseUrl(env)}/v2/payments`, {
          method: "POST",
          headers: squareHeaders(env),
          body: JSON.stringify({
            idempotency_key: crypto.randomUUID(),
            source_id: sourceId,
            amount_money: { amount: Number(row.amount_cents), currency: "USD" },
            location_id: locId,
            reference_id: orderId,
            autocomplete: true,
            note: `bolu:kind=${row.kind};email=${row.customer_email || ""}`,
          }),
        });
        const payJson = await payRes.json().catch(() => ({}));
        if (!payRes.ok || payJson?.payment?.status !== "COMPLETED") {
          const errMsg = payJson?.errors?.[0]?.detail || `Square payment status: ${payJson?.payment?.status || "FAILED"}`;
          return jsonResp({ ok: false, error: errMsg }, payRes.ok ? 402 : payRes.status);
        }
        const fulfillment = await fulfillSquareOrderInD1(env, orderId);
        return jsonResp({
          ok: true,
          paid: true,
          order_id: orderId,
          square_payment_id: String(payJson.payment.id || ""),
          ...fulfillment,
        });
      }

      // --- Automatic Order Status Poll (used by Bólú Desktop overlay to auto-activate & open Homepage) ---
      if (request.method === "GET" && path === "/v1/billing/order-status") {
        if (!env.DB) return jsonResp({ ok: false, error: "D1 database not bound." }, 503);
        const orderId = String(url.searchParams.get("order_id") || "").trim();
        if (!orderId) return jsonResp({ ok: false, error: "order_id is required." }, 400);
        const row = await env.DB.prepare(
          "SELECT order_id, kind, license_key, customer_email, amount_cents, status FROM payment_orders WHERE order_id = ?"
        )
          .bind(orderId)
          .first();
        if (!row) return jsonResp({ ok: false, error: "Order not found." }, 404);

        let finalLicenseKey = row.license_key || "";
        if (row.status === "fulfilled" && row.customer_email) {
          const u = await env.DB.prepare("SELECT license_key FROM users WHERE email = ?")
            .bind(row.customer_email.toLowerCase())
            .first();
          if (u && u.license_key) finalLicenseKey = u.license_key;
        }
        const balCents = row.customer_email ? await getWalletBalanceCents(env, row.customer_email.toLowerCase()) : 0;
        return jsonResp({
          ok: true,
          order_id: orderId,
          kind: row.kind,
          status: row.status,
          paid: row.status === "fulfilled",
          license_key: finalLicenseKey,
          wallet_balance_usd: Number((balCents / 100).toFixed(2)),
        });
      }

      if (request.method === "POST" && path === "/v1/billing/confirm") {
        if (!env.SQUARE_ACCESS_TOKEN) return jsonResp({ ok: false, error: "Square is not configured." }, 501);
        const body = await request.json().catch(() => ({}));
        const orderId = String(body.order_id || "").trim();
        if (!orderId) return jsonResp({ ok: false, error: "order_id is required." }, 400);

        const sqRes = await fetch(`${squareBaseUrl(env)}/v2/orders/${encodeURIComponent(orderId)}`, {
          headers: squareHeaders(env),
        });
        const sqJson = await sqRes.json().catch(() => ({}));
        if (!sqRes.ok) {
          return jsonResp({ ok: false, error: sqJson?.errors?.[0]?.detail || "Could not fetch Square order." }, sqRes.status);
        }
        const order = sqJson.order || {};
        const hasPaidTender = Array.isArray(order.tenders) && order.tenders.length > 0;
        const isPaid = order.state === "COMPLETED" || hasPaidTender;
        if (!isPaid) {
          return jsonResp({ ok: false, paid: false, order_state: order.state || "OPEN", message: "Order has not been paid yet." }, 202);
        }
        const fulfillment = await fulfillSquareOrderInD1(env, orderId);
        return jsonResp({ ok: true, paid: true, order_id: orderId, ...fulfillment });
      }

      if (request.method === "POST" && path === "/v1/billing/webhook") {
        const rawBody = await request.text();
        const validSig = await verifySquareSignature(request, rawBody, env);
        if (!validSig) return jsonResp({ error: "Invalid Square webhook signature." }, 401);

        let evt = null;
        try {
          evt = JSON.parse(rawBody);
        } catch (_) {
          return jsonResp({ error: "Invalid JSON webhook payload." }, 400);
        }

        const evtType = String(evt?.type || "");
        const paymentObj = evt?.data?.object?.payment;
        const orderObj = evt?.data?.object?.order_updated || evt?.data?.object?.order;

        if (paymentObj && paymentObj.status === "COMPLETED") {
          const targetOrderId = String(paymentObj.reference_id || paymentObj.order_id || "").trim();
          if (targetOrderId) {
            const res = await fulfillSquareOrderInD1(env, targetOrderId);
            return jsonResp({ received: true, provider: "square", event: evtType, ...res });
          }
        }
        if (orderObj && orderObj.state === "COMPLETED" && (orderObj.order_id || orderObj.id)) {
          const res = await fulfillSquareOrderInD1(env, String(orderObj.order_id || orderObj.id));
          return jsonResp({ received: true, provider: "square", event: evtType, ...res });
        }
        return jsonResp({ received: true, provider: "square", event: evtType });
      }

      // --- Keygen Webhook Receiver (syncs license renew/suspend/expire/revoke & machine delete to D1) ---
      if (request.method === "POST" && path === "/v1/keygen/webhook") {
        const rawBody = await request.text();
        let evt = null;
        try {
          evt = JSON.parse(rawBody);
        } catch (_) {
          return jsonResp({ error: "Invalid Keygen webhook JSON." }, 400);
        }
        const evtType = String(evt?.data?.attributes?.event || evt?.event || "");
        let payloadObj = evt?.data?.attributes?.payload;
        if (typeof payloadObj === "string") {
          try {
            payloadObj = JSON.parse(payloadObj);
          } catch (_) {
            payloadObj = {};
          }
        }
        const dataObj = payloadObj?.data || {};
        const attrs = dataObj?.attributes || {};
        const licKey = String(attrs.key || "").trim();
        const now = new Date().toISOString();

        if (env.DB && licKey) {
          if (evtType === "license.suspended" || evtType === "license.expired" || evtType === "license.revoked" || evtType === "license.deleted") {
            const nextStatus = evtType.split(".")[1] || "inactive";
            await env.DB.prepare(
              "UPDATE licenses SET status = ?, subscription_status = ? WHERE license_key = ?"
            )
              .bind(nextStatus, "inactive", licKey)
              .run();
          } else if (evtType === "license.renewed" || evtType === "license.reinstated" || evtType === "license.created") {
            const expiry = String(attrs.expiry || "");
            await env.DB.prepare(
              "INSERT INTO licenses (license_key, customer_email, tier, plan_price_cents, subscription_status, status, expires_at, created_at) " +
                "VALUES (?, ?, 'pro', 2500, 'active', 'active', ?, ?) " +
                "ON CONFLICT(license_key) DO UPDATE SET status='active', subscription_status='active', expires_at=excluded.expires_at"
            )
              .bind(licKey, String(attrs?.metadata?.email || ""), expiry, now)
              .run();
          }
        }
        if (env.DB && evtType === "machine.deleted" && dataObj?.id) {
          await env.DB.prepare("UPDATE machines SET status = 'deleted' WHERE keygen_machine_id = ?")
            .bind(String(dataObj.id))
            .run();
        }
        return jsonResp({ received: true, provider: "keygen", event: evtType });
      }

      // --- User Registration, Login, Forgot/Reset Password & Machine-Bound Keygen License Activation ---
      if (request.method === "POST" && path === "/v1/auth/register") {
        if (!env.DB) return jsonResp({ ok: false, error: "D1 database not bound." }, 503);
        const body = await request.json().catch(() => ({}));
        const email = String(body.email || "").trim().toLowerCase();
        const password = String(body.password || "");
        const displayName = String(body.display_name || body.username || "").trim().slice(0, 60);
        const recoveryPhrase = String(body.recovery_phrase || "").trim();
        if (!isValidEmail(email)) {
          return jsonResp({ ok: false, error: "Please enter a valid email address (e.g. name@domain.com)." }, 400);
        }
        if (displayName.length < 2) {
          return jsonResp({ ok: false, error: "Username / display name is required (at least 2 characters)." }, 400);
        }
        if (password.length < 8) {
          return jsonResp({ ok: false, error: "Password must be at least 8 characters." }, 400);
        }

        const existingEmail = await env.DB.prepare("SELECT id FROM users WHERE email = ?").bind(email).first();
        if (existingEmail) {
          return jsonResp({ ok: false, error: "This email is already registered. Please use a different email or sign in." }, 409);
        }
        const existingUser = await env.DB.prepare("SELECT id FROM users WHERE LOWER(display_name) = LOWER(?)").bind(displayName).first();
        if (existingUser) {
          return jsonResp({ ok: false, error: "This username is already taken. Please choose a different username." }, 409);
        }

        const userId = crypto.randomUUID();
        const pwHash = await hashPassword(password);
        const recHash = recoveryPhrase ? await hashPassword(recoveryPhrase.toLowerCase()) : "";
        const now = new Date().toISOString();
        await env.DB.prepare(
          "INSERT INTO users (id, email, display_name, password_hash, recovery_hash, license_key, created_at, updated_at) VALUES (?, ?, ?, ?, ?, '', ?, ?)"
        )
          .bind(userId, email, displayName, pwHash, recHash, now, now)
          .run();
        await env.DB.prepare(
          "INSERT INTO wallets (account_id, balance_cents, updated_at) VALUES (?, 0, ?) ON CONFLICT(account_id) DO NOTHING"
        )
          .bind(email, now)
          .run();

        return jsonResp(
          {
            ok: true,
            user: { id: userId, email, display_name: displayName, tier: "free", license_key: "", wallet_balance_usd: 0.0 },
            free_access: ["Sunny 24kHz Voice", "AI Pictures & Offline Previz", "3D Stage & Sketch Board"],
            upgrade_plan: { price_usd: 25.0, interval: "yearly", video_per_sec_usd: 0.9, min_wallet_topup_usd: 5.0 },
          },
          201
        );
      }

      if (request.method === "POST" && path === "/v1/auth/forgot-password") {
        if (!env.DB) return jsonResp({ ok: false, error: "D1 database not bound." }, 503);
        const body = await request.json().catch(() => ({}));
        const email = String(body.email || "").trim().toLowerCase();
        if (!isValidEmail(email)) {
          return jsonResp({ ok: false, error: "Please enter a valid email address." }, 400);
        }
        const user = await env.DB.prepare("SELECT id, email, display_name FROM users WHERE email = ?").bind(email).first();
        if (!user) {
          return jsonResp({ ok: false, error: "No account found with that email address." }, 404);
        }

        const code = generateResetCode();
        const now = new Date().toISOString();
        const expiresAt = new Date(Date.now() + 15 * 60 * 1000).toISOString();
        await env.DB.prepare("UPDATE password_resets SET used = 1 WHERE email = ? AND used = 0").bind(email).run();
        await env.DB.prepare(
          "INSERT INTO password_resets (id, email, code, expires_at, used, created_at) VALUES (?, ?, ?, ?, 0, ?)"
        )
          .bind(crypto.randomUUID(), email, code, expiresAt, now)
          .run();

        let emailSent = false;
        if (env.RESEND_API_KEY) {
          try {
            const fromAddr = String(env.MAIL_FROM || "Bolu Support <no-reply@grrn.ng>");
            const mRes = await fetch("https://api.resend.com/emails", {
              method: "POST",
              headers: { Authorization: `Bearer ${env.RESEND_API_KEY}`, "Content-Type": "application/json" },
              body: JSON.stringify({
                from: fromAddr,
                to: [email],
                subject: "Bolu Password Reset Code",
                text: `Hello ${user.display_name || "Creator"},\n\nYour Bolu password reset code is: ${code}\n\nThis code expires in 15 minutes.`,
              }),
            });
            emailSent = mRes.ok;
          } catch (_) {
            emailSent = false;
          }
        }

        return jsonResp({
          ok: true,
          email,
          email_sent: emailSent,
          expires_in_minutes: 15,
          message: emailSent
            ? "Password reset code sent to your email (valid for 15 minutes)."
            : "Password reset code generated (valid for 15 minutes). Configure RESEND_API_KEY to deliver by email.",
          ...(!emailSent ? { reset_code: code } : {}),
        });
      }

      if (request.method === "POST" && path === "/v1/auth/reset-password") {
        if (!env.DB) return jsonResp({ ok: false, error: "D1 database not bound." }, 503);
        const body = await request.json().catch(() => ({}));
        const email = String(body.email || "").trim().toLowerCase();
        const username = String(body.username || body.display_name || "").trim();
        const recoveryPhrase = String(body.recovery_phrase || body.code || "").trim();
        const newPassword = String(body.new_password || "");
        if (!isValidEmail(email)) return jsonResp({ ok: false, error: "Please enter a valid email address." }, 400);
        if (!username) return jsonResp({ ok: false, error: "Please enter your account username." }, 400);
        if (!recoveryPhrase) return jsonResp({ ok: false, error: "Enter your Recovery Phrase (or active License Key)." }, 400);
        if (newPassword.length < 8) return jsonResp({ ok: false, error: "New password must be at least 8 characters." }, 400);

        const user = await env.DB.prepare(
          "SELECT id, display_name, recovery_hash, license_key FROM users WHERE email = ?"
        )
          .bind(email)
          .first();
        if (!user || String(user.display_name || "").toLowerCase() !== username.toLowerCase()) {
          return jsonResp({ ok: false, error: "Account email and username do not match." }, 401);
        }

        let verified = false;
        if (user.recovery_hash && (await verifyPassword(recoveryPhrase.toLowerCase(), user.recovery_hash))) {
          verified = true;
        } else if (user.license_key && recoveryPhrase === user.license_key) {
          verified = true;
        }
        if (!verified) {
          return jsonResp({ ok: false, error: "Invalid Recovery Phrase or License Key." }, 401);
        }

        const now = new Date().toISOString();
        const newHash = await hashPassword(newPassword);
        await env.DB.prepare("UPDATE users SET password_hash = ?, updated_at = ? WHERE email = ?")
          .bind(newHash, now, email)
          .run();

        return jsonResp({ ok: true, message: "Password updated successfully. You can now sign in with your new password." });
      }

      if (request.method === "POST" && path === "/v1/auth/login") {
        if (!env.DB) return jsonResp({ ok: false, error: "D1 database not bound." }, 503);
        const body = await request.json().catch(() => ({}));
        const email = String(body.email || "").trim().toLowerCase();
        const password = String(body.password || "");
        const user = await env.DB.prepare(
          "SELECT id, email, display_name, password_hash, license_key, keygen_license_id FROM users WHERE email = ?"
        )
          .bind(email)
          .first();
        if (!user || !(await verifyPassword(password, user.password_hash))) {
          return jsonResp({ ok: false, error: "Invalid email or password." }, 401);
        }
        let subStatus = "free";
        let walletCents = await getWalletBalanceCents(env, user.email);
        if (user.license_key) {
          const lic = await env.DB.prepare(
            "SELECT subscription_status, video_balance_cents FROM licenses WHERE license_key = ?"
          )
            .bind(user.license_key)
            .first();
          if (lic) {
            subStatus = lic.subscription_status;
            if (walletCents === 0 && Number(lic.video_balance_cents || 0) > 0) {
              walletCents = Number(lic.video_balance_cents);
            }
          }
        }
        return jsonResp({
          ok: true,
          user: {
            id: user.id,
            email: user.email,
            display_name: user.display_name,
            license_key: user.license_key,
            subscription_status: subStatus,
            wallet_balance_usd: Number((walletCents / 100).toFixed(2)),
            video_balance_usd: Number((walletCents / 100).toFixed(2)),
          },
        });
      }

      if (request.method === "POST" && path === "/v1/license/activate") {
        if (!env.DB) return jsonResp({ ok: false, error: "D1 database not bound." }, 503);
        const body = await request.json().catch(() => ({}));
        const key = getLicenseHeader(request) || String(body.license_key || "").trim();
        const fingerprint = String(body.fingerprint || "").trim();
        const hostname = String(body.hostname || "").trim().slice(0, 120);
        const platform = String(body.platform || "").trim().slice(0, 60);
        if (!key || !fingerprint) {
          return jsonResp({ ok: false, error: "license_key and machine fingerprint are required." }, 400);
        }

        let keygenMachineId = "";
        if (keygenConfigured(env)) {
          const kgVal = await keygenValidateLicense(env, key, fingerprint);
          if (kgVal && !kgVal.valid && (kgVal.code === "NO_MACHINE" || kgVal.code === "NO_MACHINES") && kgVal.keygen_license_id) {
            const act = await keygenActivateMachine(env, kgVal.keygen_license_id, key, fingerprint, hostname, platform);
            if (!act || !act.ok) {
              return jsonResp({ ok: false, error: act?.error || "Keygen machine activation rejected." }, 403);
            }
            keygenMachineId = act.keygen_machine_id || "";
          } else if (kgVal && !kgVal.valid && kgVal.code !== "FINGERPRINT_SCOPE_MISMATCH") {
            return jsonResp({ ok: false, error: kgVal.detail || `License invalid (${kgVal.code})` }, 403);
          } else if (kgVal && kgVal.code === "FINGERPRINT_SCOPE_MISMATCH" && kgVal.keygen_license_id) {
            const act = await keygenActivateMachine(env, kgVal.keygen_license_id, key, fingerprint, hostname, platform);
            if (!act || !act.ok) {
              return jsonResp({ ok: false, error: act?.error || "Machine limit reached for this license." }, 403);
            }
            keygenMachineId = act.keygen_machine_id || "";
          }
        }

        const now = new Date().toISOString();
        await env.DB.prepare(
          "INSERT INTO machines (id, license_key, fingerprint, hostname, platform, keygen_machine_id, status, last_seen_at, created_at) " +
            "VALUES (?, ?, ?, ?, ?, ?, 'active', ?, ?) " +
            "ON CONFLICT(license_key, fingerprint) DO UPDATE SET last_seen_at=excluded.last_seen_at, hostname=excluded.hostname"
        )
          .bind(crypto.randomUUID(), key, fingerprint, hostname, platform, keygenMachineId, now, now)
          .run();

        return jsonResp({
          ok: true,
          activated: true,
          license_key: key,
          fingerprint,
          keygen_machine_id: keygenMachineId,
          provider: keygenConfigured(env) ? "keygen+d1" : "d1",
        });
      }

      if (request.method === "POST" && path === "/v1/license/verify") {
        const body = await request.json().catch(() => ({}));
        const key = getLicenseHeader(request) || String(body.license_key || "").trim();
        const fingerprint = String(body.fingerprint || "").trim();
        if (key && keygenConfigured(env)) {
          const kg = await keygenValidateLicense(env, key, fingerprint);
          if (kg && !kg.valid) {
            return jsonResp({ valid: false, provider: "keygen", code: kg.code, error: kg.detail || "Invalid Keygen license." }, 403);
          }
          if (kg && kg.valid) {
            return jsonResp({ valid: true, provider: "keygen", keygen_license_id: kg.keygen_license_id, expiry: kg.expiry });
          }
        }
        const auth = await authorizeAndCharge(request, env, path, "license_check", 0);
        if (!auth.ok) return jsonResp({ valid: false, error: auth.error }, auth.status);
        return jsonResp(auth.license);
      }

      // --- Admin Endpoints (Operator Only) ---
      if (request.method === "POST" && path === "/v1/admin/licenses/issue") {
        if (!isAdminAuthorized(request, env)) return jsonResp({ error: "Unauthorized admin request." }, 401);
        if (!env.DB) return jsonResp({ error: "D1 database (env.DB) must be bound." }, 400);

        const body = await request.json().catch(() => ({}));
        const tier = String(body.tier || "starter").toLowerCase();
        const monthlyCredits = Number(body.monthly_credits || (tier === "pro" ? 1000 : 200));
        const key = (body.license_key || generateLicenseCode(tier)).trim();
        const email = String(body.customer_email || "").trim();
        const expiresAt = String(body.expires_at || "").trim();
        const now = new Date().toISOString();

        await env.DB.prepare(
          "INSERT INTO licenses (license_key, customer_email, tier, monthly_credits, used_credits, status, expires_at, created_at) VALUES (?, ?, ?, ?, 0, 'active', ?, ?)"
        )
          .bind(key, email, tier, monthlyCredits, expiresAt, now)
          .run();

        return jsonResp(
          { license_key: key, tier, monthly_credits: monthlyCredits, customer_email: email, status: "active", created_at: now },
          201
        );
      }

      if (request.method === "POST" && path === "/v1/admin/gpu-upstream") {
        if (!isAdminAuthorized(request, env)) return jsonResp({ error: "Unauthorized admin request." }, 401);
        if (!env.DB) return jsonResp({ error: "D1 database (env.DB) must be bound to persist runtime_config." }, 400);

        const body = await request.json().catch(() => ({}));
        const now = new Date().toISOString();
        const gpuUrl = String(body.gpu_upstream_url || "").trim();
        const gpuToken = String(body.gpu_upstream_token || "").trim();

        for (const [k, v] of [
          ["gpu_upstream_url", gpuUrl],
          ["gpu_upstream_token", gpuToken],
        ]) {
          await env.DB.prepare(
            "INSERT INTO runtime_config (key, value, updated_at) VALUES (?, ?, ?) ON CONFLICT(key) DO UPDATE SET value=excluded.value, updated_at=excluded.updated_at"
          )
            .bind(k, v, now)
            .run();
        }
        return jsonResp({ ok: true, gpu_upstream_active: Boolean(gpuUrl), updated_at: now });
      }

      // --- Async GPU Job Status & Result Proxy (eliminates Cloudflare 100s 524 timeouts) ---
      if (request.method === "GET" && path.startsWith("/v1/gpu/jobs/")) {
        const { gpuUrl, gpuToken } = await getHiddenGpuUpstream(env);
        if (!gpuUrl) return jsonResp({ error: "GPU upstream not configured" }, 503);
        const rest = path.slice("/v1/gpu/jobs/".length);
        const upHeaders = {};
        if (gpuToken) upHeaders["Authorization"] = `Bearer ${gpuToken}`;
        const up = await fetch(`${gpuUrl}/v1/video/jobs/${rest}`, { headers: upHeaders });
        return new Response(up.body, {
          status: up.status,
          headers: {
            "Content-Type": up.headers.get("Content-Type") || "application/json",
            ...(up.headers.get("X-Bolu-Backend") ? { "X-Bolu-Backend": up.headers.get("X-Bolu-Backend") } : {}),
            ...CORS_HEADERS,
          },
        });
      }

      // --- Unified End-User Generation Router (/v1/generate) ---
      if (request.method === "POST" && path === "/v1/generate") {
        const body = await request.json().catch(() => ({}));
        const style = String(body.style || "flux").toLowerCase();
        const prompt = String(body.prompt || "Photorealistic cinematic scene").slice(0, 4000);
        const inputKind = String(body.input_kind || "sketch");
        const framesB64 = Array.isArray(body.frames_b64) ? body.frames_b64 : [];
        const audioB64 = typeof body.audio_b64 === "string" ? body.audio_b64 : "";
        const rawTurns = Array.isArray(body.turns) ? body.turns : [];
        const { gpuUrl, gpuToken } = await getHiddenGpuUpstream(env);

        // 1. Direct Cloudflare Partner Video Generation (alibaba/wan-3.0, google/veo-3.1-fast, runwayml/gen-4.5)
        // Metered at $0.99/sec (+ $25/mo Pro Subscription when REQUIRE_LICENSE="true").
        if (env.AI && env.CF_VIDEO_MODEL) {
          const modelName = String(env.CF_VIDEO_MODEL).trim();
          const isWan = modelName.includes("wan-");
          const isVeo = modelName.includes("veo");
          const ratioMap = { "16:9": "16:9", "9:16": "9:16", "1:1": "1:1", "4:3": "4:3", "3:4": "3:4", "21:9": "16:9" };
          const ratio = ratioMap[String(body.aspect_ratio || body.aspect || "16:9")] || "16:9";
          const rawDur = Number(body.duration_sec ?? body.duration ?? 5);
          const clipDur = isWan
            ? Math.max(1, Math.min(15, Math.round(rawDur)))
            : isVeo
              ? Math.max(4, Math.min(8, Math.round(rawDur)))
              : Math.max(4, Math.min(10, Math.round(rawDur)));
          const reqRes = String(body.resolution || (style === "lucid" ? "720P" : "480P")).toUpperCase();
          const safeRes = ["480P", "720P", "1080P"].includes(reqRes) ? reqRes : "720P";

          const auth = await authorizeAndChargeVideo(request, env, clipDur, modelName, safeRes, body);
          if (!auth.ok) return jsonResp({ error: auth.error, code: auth.code || "LOW_CREDIT", balance_usd: auth.balance_usd ?? 0, required_usd: auth.required_usd ?? 0 }, auth.status);

          const directed = await runSunnyDirection(env, prompt, inputKind, Math.max(1, framesB64.length));

          const vidInput = isWan
            ? {
                prompt: directed.slice(0, 2400),
                resolution: safeRes,
                ratio,
                duration: clipDur,
              }
            : isVeo
              ? {
                  prompt: directed.slice(0, 2000),
                  duration: `${clipDur}s`,
                  aspect_ratio: ratio,
                  resolution: "720p",
                }
              : {
                  prompt: directed.slice(0, 2000),
                  duration: clipDur,
                  ratio: ratio === "9:16" ? "720:1280" : "1280:720",
                  ...(framesB64.length > 0 ? { promptImage: framesB64[0] } : {}),
                };

          try {
            const runOpts = env.CF_AI_GATEWAY_ID ? { gateway: { id: env.CF_AI_GATEWAY_ID } } : undefined;
            const gwRes = runOpts
              ? await env.AI.run(modelName, vidInput, runOpts)
              : await env.AI.run(modelName, vidInput);

            if (gwRes instanceof Response || gwRes instanceof ReadableStream || gwRes instanceof Uint8Array) {
              return new Response(gwRes instanceof Response ? gwRes.body : gwRes, {
                status: 200,
                headers: {
                  "Content-Type": "video/mp4",
                  "X-Bolu-Backend": `bolu_cloud_video (${modelName})`,
                  ...CORS_HEADERS,
                },
              });
            }
            const vidUrl =
              gwRes?.result?.video_url ||
              gwRes?.result?.video ||
              gwRes?.video_url ||
              gwRes?.video ||
              gwRes?.output?.[0] ||
              gwRes?.url;
            if (typeof vidUrl === "string" && vidUrl.startsWith("http")) {
              const vidFetch = await fetch(vidUrl);
              if (vidFetch.ok) {
                return new Response(vidFetch.body, {
                  status: 200,
                  headers: {
                    "Content-Type": vidFetch.headers.get("Content-Type") || "video/mp4",
                    "X-Bolu-Backend": `bolu_cloud_video (${modelName})`,
                    ...CORS_HEADERS,
                  },
                });
              }
            }
            const vidB64 = gwRes?.result?.video_base64 || gwRes?.video_base64;
            if (typeof vidB64 === "string" && vidB64.length > 256) {
              const raw = Uint8Array.from(atob(vidB64.split(",").pop()), (c) => c.charCodeAt(0));
              return new Response(raw, {
                status: 200,
                headers: {
                  "Content-Type": "video/mp4",
                  "X-Bolu-Backend": `bolu_cloud_video (${modelName})`,
                  ...CORS_HEADERS,
                },
              });
            }
          } catch (err) {
            const msg = String(err && err.message ? err.message : err);
            if (msg.includes("2021") || msg.toLowerCase().includes("unified billing")) {
              return jsonResp(
                {
                  error: `Cloudflare ${modelName} requires Unified Billing credits: add credits in Cloudflare Dashboard -> AI -> AI Gateway.`,
                },
                402
              );
            }
            // Fall through cleanly if upstream video model is temporarily unavailable
          }
        }

        // 2. Route to hidden Open-Source GPU upstream (Speech-to-Video + Multi-Turn Lip-Sync) when online
        if (gpuUrl) {
          const auth = await authorizeAndChargeVideo(request, env, Number(body.duration_sec ?? body.duration ?? 5), "bolu_gpu_upstream", "480P", body);
          if (!auth.ok) return jsonResp({ error: auth.error, code: auth.code || "LOW_CREDIT" }, auth.status);

          const directed = rawTurns.length > 0 ? prompt : await runSunnyDirection(env, prompt, inputKind, Math.max(1, framesB64.length));
          const upHeaders = { "Content-Type": "application/json" };
          if (gpuToken) upHeaders["Authorization"] = `Bearer ${gpuToken}`;

          const [w, h] = aspectDimensions(body.aspect_ratio);

          // For multi-turn screenplays, pre-render a photorealistic establishing keyframe for Turn 0
          // and for any turn that switches to a brand-new scene heading (e.g. SCENE 1 -> SCENE 2),
          // while within the same scene the GPU chains Turn N's last frame -> Turn N+1 for continuity!
          let enrichedTurns = rawTurns;
          if (env.AI && rawTurns.length > 0) {
            enrichedTurns = [];
            let lastScene = null;
            for (let i = 0; i < rawTurns.length; i++) {
              const t = { ...rawTurns[i] };
              const sceneKey = String(t.scene_heading || "").trim();
              if (i === 0 || t.lip_sync || (sceneKey && sceneKey !== lastScene)) {
                try {
                  const keyPrompt =
                    `Ultra-photorealistic 35mm live-action cinema film still, natural human face clearly visible for speaking, ` +
                    `authentic location detail, dramatic cinema lighting, zero CGI toys or studio grids. ${String(t.prompt || prompt).slice(0, 700)}`;
                  const imgRes = await runImageModel(env, "flux", keyPrompt, null, [], null, w, h);
                  const b64 = await aiResultToBase64(imgRes);
                  if (b64) t.init_frame_b64 = `data:image/png;base64,${b64}`;
                } catch (_) {
                  // GPU will still render from text or chained frame
                }
                lastScene = sceneKey || lastScene;
              }
              enrichedTurns.push(t);
            }
          }

          // For single-shot 3D stage / 2D sketch, pre-render photorealistic Frame 0 so GPU animates living subjects
          let gpuFrames = framesB64;
          if (env.AI && enrichedTurns.length === 0 && framesB64.length > 0 && (inputKind === "stage_3d" || inputKind === "sketch")) {
            try {
              const heroCue =
                `Ultra-photorealistic live-action 35mm cinema still. Use input image 0 ONLY as a rough composition and pose layout guide; ` +
                `COMPLETELY REPLACE the dark 3D viewport, floor grid, studio walls, and plastic mannequin/sketch shapes with a real-world natural environment, ` +
                `living photorealistic subjects, real skin/fur/scales/textures, and dramatic cinema lighting. ` +
                `Never show any 3D grid, mannequin, toy, or wireframe. ${directed}`;
              const heroRes = await runImageModel(env, "img2img", heroCue, null, [framesB64[0]], null, w, h);
              const heroB64 = await aiResultToBase64(heroRes);
              if (heroB64) {
                gpuFrames = [`data:image/png;base64,${heroB64}`];
              }
            } catch (_) {
              // Fall back to raw frame if pre-render fails
            }
          }

          try {
            const gpuPayload = JSON.stringify({
              prompt: directed,
              aspect_ratio: body.aspect_ratio || "16:9",
              duration_sec: Number(body.duration_sec || 4.0),
              fps: Number(body.fps || 24),
              frames_b64: gpuFrames,
              audio_b64: audioB64,
              multi_turn: Boolean(body.multi_turn || enrichedTurns.length > 0),
              turns: enrichedTurns,
            });
            // Prefer async GPU job submission so long multi-turn renders never hit Cloudflare's 100s 524 timeout
            const asyncResp = await fetch(`${gpuUrl}/v1/video/jobs`, {
              method: "POST",
              headers: upHeaders,
              body: gpuPayload,
            });
            if (asyncResp.ok) {
              const asyncData = await asyncResp.json().catch(() => ({}));
              if (asyncData && asyncData.job_id) {
                return jsonResp({
                  mode: "gpu_async_job",
                  gpu_job_id: asyncData.job_id,
                  directed_prompt: directed,
                  backend: "bolu_cloud_gpu_s2v",
                });
              }
            }
            const upstreamResp = await fetch(`${gpuUrl}/v1/video/generate`, {
              method: "POST",
              headers: upHeaders,
              body: gpuPayload,
            });
            if (upstreamResp.ok) {
              return new Response(upstreamResp.body, {
                status: 200,
                headers: {
                  "Content-Type": upstreamResp.headers.get("Content-Type") || "video/mp4",
                  "X-Bolu-Backend": upstreamResp.headers.get("X-Bolu-Backend") || "bolu_cloud_gpu_s2v",
                  ...CORS_HEADERS,
                },
              });
            }
          } catch (_) {
            // Fall through seamlessly to Gateway or Workers AI keyframes if GPU tunnel sleeps
          }
        }

        // 3. Built-in Cloudflare Workers AI pose-matched keyframe sequence
        if (!env.AI) {
          return jsonResp({ error: "Cloudflare Workers AI binding [ai] is not configured." }, 500);
        }

        const effectiveStyle = framesB64.length > 0 ? "img2img" : style;
        const modelId = effectiveStyle === "lucid" ? MODELS.lucid : effectiveStyle === "img2img" ? MODELS.img2img : MODELS.flux;
        const auth = await authorizeAndCharge(request, env, path, modelId, CREDIT_COSTS.cinema_frames_pack);
        if (!auth.ok) return jsonResp({ error: auth.error }, auth.status);

        const directed = await runSunnyDirection(env, prompt, inputKind, Math.max(1, framesB64.length));
        const [w, h] = aspectDimensions(body.aspect_ratio);
        const outFrames = [];

        if (framesB64.length > 1) {
          const sampleCount = Math.min(4, framesB64.length);
          let anchorB64 = null;
          for (let i = 0; i < sampleCount; i++) {
            const idx = Math.round((i * (framesB64.length - 1)) / (sampleCount - 1));
            let imgRes;
            if (i === 0) {
              const cue0 =
                `Ultra-photorealistic live-action 35mm film still. Use the reference image ONLY for rough subject placement and pose; ` +
                `COMPLETELY REPLACE any dark 3D viewport background, floor grid, studio walls, or plastic mannequin/sketch shapes with a rich real-world environment, ` +
                `living photorealistic subjects, and natural cinematic lighting. Zero 3D grid, zero mannequins, zero toys. ${directed}`;
              imgRes = await runImageModel(env, "img2img", cue0, null, [framesB64[idx]], null, w, h);
            } else {
              // Put photorealistic anchorB64 FIRST (input_image_0) so FLUX strictly preserves the real-world environment & living subjects,
              // and never leaks the raw 3D viewport grid or plastic dummy shapes from the pose guide!
              const beatNote =
                i === sampleCount - 1
                  ? "final motion beat with dynamic follow-through and subtle cinematic camera push-in"
                  : `mid-action motion beat ${i + 1} with natural body movement, flowing motion, and continuous lighting`;
              const cueNext =
                `Seamless photorealistic live-action film continuation of input image 0 (${beatNote}). ` +
                `Keep the EXACT same real-world environment, sky, ground, lighting, and living photorealistic subjects from input image 0 while advancing their motion naturally. ` +
                `Never show any 3D grid floor, dark studio wall, or plastic mannequin. ${directed}`;
              imgRes = await runImageModel(env, "img2img", cueNext, null, [anchorB64], null, w, h);
            }
            const b64 = await aiResultToBase64(imgRes);
            if (i === 0) anchorB64 = b64;
            outFrames.push(b64);
          }
        } else {
          const numBeats = Number(body.duration_sec || 4.0) > 4.5 ? 3 : 2;
          const beatCues = [
            `Ultra-photorealistic live-action 35mm cinema still; completely replace any 3D grid, mannequin, or sketch lines with real-world environments and living subjects. ${directed}`,
            `Seamless photorealistic film continuation of input image 0 with natural dynamic motion and continuous lighting, zero 3D grid or mannequins. ${directed}`,
            `Dramatic photorealistic cinema follow-through continuation of input image 0 with crisp depth of field, zero 3D grid or mannequins. ${directed}`,
          ];
          let anchorB64 = null;
          for (let i = 0; i < numBeats; i++) {
            const refList = i === 0 ? framesB64 : anchorB64 ? [anchorB64] : framesB64;
            const imgRes = await runImageModel(env, effectiveStyle, beatCues[i], i === 0 ? body.image_bytes : null, refList, null, w, h);
            const b64 = await aiResultToBase64(imgRes);
            if (i === 0 && effectiveStyle === "img2img") anchorB64 = b64;
            outFrames.push(b64);
          }
        }

        return jsonResp({
          mode: framesB64.length > 0 ? "pose_motion_frames" : "cinema_frames",
          backend: `bolu_cloud_ai (${effectiveStyle})`,
          directed_prompt: directed,
          frames_b64: outFrames,
          credits_remaining: auth.license.remaining_credits,
        });
      }

      if (!env.AI) {
        return jsonResp({ error: "Cloudflare Workers AI binding [ai] is missing on this worker." }, 500);
      }

      // --- FREE Tier Endpoints (Sunny Voice, AI Pictures, AI Scene Director, Story & Script Assistant) ---
      if (request.method === "POST" && path === "/v1/ai/assist") {
        const body = await request.json().catch(() => ({}));
        const mode = String(body.mode || "story_write").toLowerCase();
        const userPrompt = String(body.prompt || "").slice(0, 2000);
        const content = String(body.content || "").slice(0, 8000);

        const sysByMode = {
          story_write:
            "You are Bólú Cinema's expert screenwriter. Write or expand the user's idea into clean Fountain screenplay format (TITLE, INT./EXT. scene headings, vivid visual action lines, CHARACTER names in ALL CAPS, natural dialogue, CUT TO:). Return ONLY the screenplay text with no markdown fences.",
          story_summarize:
            "You are Bólú Cinema's story editor. Produce a concise Logline (1-2 sentences), Key Characters, and numbered Scene Beat Summary of the screenplay. Keep it crisp and actionable.",
          story_update:
            "You are Bólú Cinema's senior script doctor. Polish and update the provided screenplay according to the user's instructions (stronger visuals, sharper dialogue, clean Fountain format). Return ONLY the updated screenplay text with no markdown fences.",
          code_write:
            "You are Bólú Engine's expert GDScript 2.0 game programmer. Write clean, production-ready, well-commented GDScript 2.0 code for Bólú Engine (extends Node/Node2D/Node3D/CharacterBody2D/CharacterBody3D, typed variables, _ready, _process/_physics_process). Return ONLY valid GDScript code with NO markdown code fences.",
          code_update:
            "You are Bólú Engine's senior GDScript 2.0 engineer. Update, fix bugs, or improve the provided GDScript according to the user's instruction. Return ONLY the complete updated GDScript code with NO markdown code fences.",
          code_summarize:
            "You are Bólú Engine's code reviewer. Summarize what this GDScript does, list its key functions/signals/exports, and note any potential bugs or improvements concisely.",
        };
        const sysPrompt = sysByMode[mode] || sysByMode.story_write;
        const userMsg = content
          ? `Instruction: ${userPrompt || "Process the content below."}\n\nCurrent Content:\n${content}`
          : `Request: ${userPrompt || "Create a compelling opening scene."}`;

        const res = await env.AI.run(MODELS.director, {
          messages: [
            { role: "system", content: sysPrompt },
            { role: "user", content: userMsg },
          ],
          max_tokens: 1400,
        });
        let text = String((res && (res.response || res.result)) || "").trim();
        // Strip accidental markdown fences if any
        text = text.replace(/^```[a-zA-Z0-9_-]*\n/, "").replace(/\n```$/, "").trim();
        return jsonResp({ ok: true, mode, text, cost_usd: 0.0, tier: "free" });
      }

      if (request.method === "POST" && path === "/v1/sunny/direct") {
        const body = await request.json().catch(() => ({}));
        const directed = await runSunnyDirection(
          env,
          String(body.prompt || "Cinematic scene").slice(0, 800),
          String(body.input_kind || "sketch"),
          Number(body.frame_count || 1)
        );
        return jsonResp({ directed_prompt: directed, cost_usd: 0.0, tier: "free" });
      }

      if (request.method === "POST" && path === "/v1/sunny/choreograph") {
        const body = await request.json().catch(() => ({}));

        const userPrompt = String(body.prompt || "").slice(0, 900);
        const charDesc = String(body.character || "").slice(0, 300);
        const durationSec = Math.max(2, Math.min(60, Number(body.duration_sec || 4)));

        const sysPrompt =
          "You choreograph 3D scenes from ANY user prompt — humans, animals/creatures, birds/dragons, robots/mechs, cars/spaceships, mixed casts, or crowds up to 200 entities! " +
          "Return ONLY valid JSON (no markdown fences) matching this schema:\n" +
          '{"actors":[{"kind":"human","color":"#3d6fa8","keyframes":[{"t_frac":0.0,"preset":"idle","px":0.0,"py":0.0,"pz":0.0,"rx":0,"ry":0,"rz":0,"sc":1.0,"joints":{"lShoulder":[0,0,-40]}}]}],"crowd":null}\n' +
          "Rules:\n" +
          '1. Set each actor `kind` to one of: "human", "quadruped" (dogs/wolves/cats/horses/lions/dinosaurs/monsters), "winged" (birds/dragons/bats/angels/butterflies), "robot" (robots/mechs/droids), "vehicle" (cars/trucks/spaceships/planes/boats/drones).\n' +
          "2. For 1..8 entities, create ONE entry in `actors` per entity (e.g. 'two humans' -> 2 actors; 'a knight and a dragon' -> 1 human + 1 winged). For large groups (>8, e.g. '100 soldiers', '50 birds', '20 cars', 'an army'), create 6 hero actors in `actors` AND set `crowd`: {\"count\":100,\"kind\":\"human\",\"formation\":\"grid|circle|flock\",\"action\":\"march|charge|fly|jump|dance|idle\",\"color\":\"#3d6fa8\"}.\n" +
          "3. Give each actor 2 to 5 keyframes sorted by t_frac (0.0 to 1.0) with distinct px (-6..6), py (0..3.5 for jump/fly), pz (-6..6), rx/ry/rz (-180..180 deg), sc (0.5..2.0).\n" +
          "4. Presets allowed: idle, tpose, stride, sprint, wave, cheer, crouch, kneel, sit, kick, punch, guard, fly, backflip, dance, bow, hips, sneak.\n" +
          "5. Joint overrides MUST be [rx,ry,rz] degree arrays (-150..150) for: pelvis, spine, chest, neck, head, lShoulder, lElbow, lWrist, rShoulder, rElbow, rWrist, lHip, lKnee, lAnkle, rHip, rKnee, rAnkle.";

        const res = await env.AI.run(MODELS.director, {
          messages: [
            { role: "system", content: sysPrompt },
            {
              role: "user",
              content: `Character/Subject: ${charDesc || "default"}. Duration: ${durationSec}s. Prompt: ${userPrompt}`,
            },
          ],
          max_tokens: 1400,
        });
        const rawVal = res && (res.response ?? res.result ?? "");
        let plan = null;
        if (rawVal && typeof rawVal === "object" && (Array.isArray(rawVal.actors) || Array.isArray(rawVal.keyframes))) {
          plan = rawVal;
        } else {
          const rawText = typeof rawVal === "string" ? rawVal.trim() : JSON.stringify(rawVal || "");
          const jsonMatch = rawText.match(/\{[\s\S]*\}/);
          if (jsonMatch) {
            try {
              plan = JSON.parse(jsonMatch[0]);
            } catch (_) {
              plan = null;
            }
          }
        }
        return jsonResp({ plan, cost_usd: 0.0, tier: "free" });
      }

      if (request.method === "POST" && path === "/v1/sunny/voice") {
        const body = await request.json().catch(() => ({}));
        const text = String(body.text || "").trim();
        if (!text) return jsonResp({ error: "Voice text cannot be empty." }, 400);
        const rawInput = String(body.speaker || body.voice || "luna").toLowerCase().trim();
        const mapped = VOICE_PROFILE_MAP[rawInput] || rawInput;
        const speaker = AURA_SPEAKERS.has(mapped) ? mapped : "luna";
        const out = await env.AI.run(MODELS.voice, { text: text.slice(0, 2000), speaker });
        return normalizeBinaryResponse(out, "audio/mpeg");
      }

      if (request.method === "POST" && path === "/v1/cinema/frame") {
        const body = await request.json().catch(() => ({}));
        const style = String(body.style || body.model || "flux").toLowerCase();

        const prompt = String(body.prompt || "Photorealistic cinematic film still").slice(0, 1200);
        const [defW, defH] = aspectDimensions(body.aspect_ratio);
        const width = Number(body.width || defW);
        const height = Number(body.height || defH);
        const out = await runImageModel(
          env,
          style,
          prompt,
          body.image_bytes,
          body.frames_b64,
          body.anchor_b64 || null,
          width,
          height
        );
        return normalizeBinaryResponse(out, "image/png");
      }

      return jsonResp({ error: "Not found" }, 404);
    } catch (err) {
      return jsonResp({ error: err.message || String(err) }, 500);
    }
  },
};
