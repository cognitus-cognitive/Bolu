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
  "Access-Control-Allow-Headers": "Content-Type, Authorization, X-Bolu-License",
};

const MODELS = {
  director: "@cf/meta/llama-3.3-70b-instruct-fp8-fast",
  voice: "@cf/deepgram/aura-2-en",
  flux: "@cf/black-forest-labs/flux-1-schnell",
  lucid: "@cf/leonardo/lucid-origin",
  img2img: "@cf/black-forest-labs/flux-2-klein-4b",
};

const PRICING = {
  subscription_monthly_cents: 2500, // $25.00 / month
  subscription_monthly_usd: 25.0,
  video_per_second_cents: 99, // $0.99 / second
  video_per_second_usd: 0.99,
  voice_usd: 0.0, // Sunny Voice: FREE
  picture_usd: 0.0, // AI Pictures: FREE
  director_usd: 0.0, // AI Scene Director (Llama 3.3): FREE
};

const CREDIT_COSTS = {
  direct: 0,
  voice: 0,
  frame: 0,
  cinema_frames_pack: 0,
  video_per_sec_cents: 99,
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

async function authorizeAndChargeVideo(request, env, durationSec, modelId, resolution = "720P") {
  const safeDur = Math.max(1, Math.min(15, Math.round(Number(durationSec || 5))));
  const costCents = safeDur * PRICING.video_per_second_cents;
  const key = getLicenseHeader(request);

  // Open during testing unless REQUIRE_LICENSE="true" is enabled for production billing.
  if (String(env.REQUIRE_LICENSE || "false").toLowerCase() !== "true") {
    if (env.DB) {
      try {
        await env.DB.prepare(
          "INSERT INTO video_usage_logs (license_key, duration_sec, cost_cents, model_id, resolution, created_at) VALUES (?, ?, ?, ?, ?, ?)"
        )
          .bind(key || "TESTING", safeDur, costCents, modelId, resolution, new Date().toISOString())
          .run();
      } catch (_) {}
    }
    return {
      ok: true,
      duration_sec: safeDur,
      cost_cents: costCents,
      cost_usd: Number((costCents / 100).toFixed(2)),
      license: {
        valid: true,
        subscription_status: "testing_open",
        video_balance_cents: 999999,
        video_balance_usd: 9999.99,
      },
    };
  }

  if (!key) {
    return {
      ok: false,
      status: 401,
      error: "AI Video requires a Bolu Pro Subscription ($25/mo) + $0.99/sec video credits. Voice & Pictures remain FREE.",
    };
  }

  if (env.DB) {
    const row = await env.DB.prepare(
      "SELECT license_key, tier, subscription_status, video_balance_cents, status, expires_at FROM licenses WHERE license_key = ?"
    )
      .bind(key)
      .first();

    if (!row) return { ok: false, status: 401, error: "Invalid Bolu license key." };
    if (row.status !== "active" || row.subscription_status !== "active") {
      return {
        ok: false,
        status: 402,
        error: "Active Bolu Pro subscription ($25/mo) is required for AI Video generation. Sunny Voice & Pictures remain FREE.",
      };
    }
    if (row.expires_at && Date.parse(row.expires_at) < Date.now()) {
      return { ok: false, status: 402, error: "Bolu Pro subscription ($25/mo) has expired. Please renew." };
    }

    const bal = Number(row.video_balance_cents || 0);
    if (bal < costCents) {
      return {
        ok: false,
        status: 402,
        error: `Insufficient video wallet balance ($${(bal / 100).toFixed(2)} available, ${safeDur}s video costs $${(costCents / 100).toFixed(2)} at $0.99/sec). Please top up.`,
      };
    }

    const upd = await env.DB.prepare(
      "UPDATE licenses SET video_balance_cents = video_balance_cents - ? WHERE license_key = ? AND video_balance_cents >= ?"
    )
      .bind(costCents, key, costCents)
      .run();
    if (!upd.meta || upd.meta.changes === 0) {
      return { ok: false, status: 402, error: "Insufficient video wallet balance ($0.99/sec)." };
    }

    await env.DB.prepare(
      "INSERT INTO video_usage_logs (license_key, duration_sec, cost_cents, model_id, resolution, created_at) VALUES (?, ?, ?, ?, ?, ?)"
    )
      .bind(key, safeDur, costCents, modelId, resolution, new Date().toISOString())
      .run();

    const nextBal = bal - costCents;
    return {
      ok: true,
      duration_sec: safeDur,
      cost_cents: costCents,
      cost_usd: Number((costCents / 100).toFixed(2)),
      license: {
        valid: true,
        subscription_status: row.subscription_status,
        video_balance_cents: nextBal,
        video_balance_usd: Number((nextBal / 100).toFixed(2)),
      },
    };
  }

  return { ok: false, status: 503, error: "D1 billing database is not bound." };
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
          gpu_upstream_active: Boolean(gpuUrl),
          video_gateway_active: Boolean(env.CF_VIDEO_MODEL),
          video_model: env.CF_VIDEO_MODEL || null,
          require_license: String(env.REQUIRE_LICENSE || "false").toLowerCase() === "true",
          pricing: PRICING,
          credit_costs: CREDIT_COSTS,
        });
      }

      // --- Public Pricing & Customer Billing Status ---
      if (request.method === "GET" && path === "/v1/billing/pricing") {
        return jsonResp({
          plan_name: "Bolu Pro Cinematic",
          subscription_monthly_usd: PRICING.subscription_monthly_usd,
          video_per_second_usd: PRICING.video_per_second_usd,
          voice_usd: PRICING.voice_usd,
          picture_usd: PRICING.picture_usd,
          director_usd: PRICING.director_usd,
          free_features: ["Sunny 24kHz Voice Synthesis", "AI Pictures & Concept Art (FLUX)", "AI Scene Director (Llama 3.3)", "3D Stage & 2D Sketch Board"],
          paid_features: ["AI Video & Game Cutscene Generation ($0.99/sec with $25/mo Pro Plan)"],
          testing_open: String(env.REQUIRE_LICENSE || "false").toLowerCase() !== "true",
          stripe_configured: Boolean(env.STRIPE_SECRET_KEY),
        });
      }

      if (request.method === "GET" && path === "/v1/billing/status") {
        const key = getLicenseHeader(request);
        const testingOpen = String(env.REQUIRE_LICENSE || "false").toLowerCase() !== "true";
        if (!key) {
          return jsonResp({
            subscription_status: testingOpen ? "testing_open" : "inactive",
            subscription_monthly_usd: PRICING.subscription_monthly_usd,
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
            subscription_monthly_usd: PRICING.subscription_monthly_usd,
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
        const kind = String(body.kind || "subscription").toLowerCase(); // "subscription" ($25/mo) | "topup" ($0.99/sec packs)
        const seconds = Math.max(10, Math.min(3600, Math.round(Number(body.seconds || 30))));
        const email = String(body.customer_email || "").trim();
        const licenseKey = getLicenseHeader(request) || String(body.license_key || "").trim();
        const successUrl = String(body.success_url || "https://bolu-cinematic-worker.support-team-461.workers.dev/v1/billing/pricing");
        const cancelUrl = String(body.cancel_url || successUrl);

        if (!env.STRIPE_SECRET_KEY) {
          return jsonResp({
            ok: false,
            stripe_configured: false,
            pricing: PRICING,
            message: "Set STRIPE_SECRET_KEY via `wrangler secret put STRIPE_SECRET_KEY` to activate live Stripe Checkout ($25/mo + $0.99/sec).",
          }, 501);
        }

        const params = new URLSearchParams();
        params.set("success_url", successUrl);
        params.set("cancel_url", cancelUrl);
        if (email) params.set("customer_email", email);
        if (licenseKey) params.set("metadata[license_key]", licenseKey);
        params.set("metadata[kind]", kind);

        if (kind === "topup") {
          const amountCents = seconds * PRICING.video_per_second_cents;
          params.set("mode", "payment");
          params.set("line_items[0][quantity]", "1");
          params.set("line_items[0][price_data][currency]", "usd");
          params.set("line_items[0][price_data][unit_amount]", String(amountCents));
          params.set("line_items[0][price_data][product_data][name]", `Bolu AI Video Credits (${seconds}s @ $0.99/sec)`);
          params.set("metadata[credit_cents]", String(amountCents));
        } else {
          params.set("mode", "subscription");
          params.set("line_items[0][quantity]", "1");
          params.set("line_items[0][price_data][currency]", "usd");
          params.set("line_items[0][price_data][unit_amount]", String(PRICING.subscription_monthly_cents));
          params.set("line_items[0][price_data][recurring][interval]", "month");
          params.set("line_items[0][price_data][product_data][name]", "Bolu Pro Cinematic Subscription ($25/mo)");
        }

        const stripeRes = await fetch("https://api.stripe.com/v1/checkout/sessions", {
          method: "POST",
          headers: {
            Authorization: `Bearer ${env.STRIPE_SECRET_KEY}`,
            "Content-Type": "application/x-www-form-urlencoded",
          },
          body: params.toString(),
        });
        const stripeJson = await stripeRes.json().catch(() => ({}));
        if (!stripeRes.ok) {
          return jsonResp({ error: stripeJson?.error?.message || "Stripe checkout failed" }, stripeRes.status);
        }
        return jsonResp({ ok: true, checkout_url: stripeJson.url, session_id: stripeJson.id });
      }

      if (request.method === "POST" && path === "/v1/billing/webhook") {
        const evt = await request.json().catch(() => null);
        if (!evt || !evt.type) return jsonResp({ error: "Invalid webhook payload" }, 400);
        if (env.DB && evt.type === "checkout.session.completed") {
          const obj = evt.data?.object || {};
          const meta = obj.metadata || {};
          const now = new Date().toISOString();
          let key = String(meta.license_key || "").trim();
          const email = String(obj.customer_details?.email || obj.customer_email || "").trim();
          if (meta.kind === "topup") {
            const creditCents = Number(meta.credit_cents || obj.amount_total || 0);
            if (key && creditCents > 0) {
              await env.DB.prepare(
                "UPDATE licenses SET video_balance_cents = video_balance_cents + ? WHERE license_key = ?"
              )
                .bind(creditCents, key)
                .run();
            }
          } else {
            if (!key) key = generateLicenseCode("pro");
            await env.DB.prepare(
              "INSERT INTO licenses (license_key, customer_email, tier, plan_price_cents, subscription_status, video_balance_cents, stripe_customer_id, stripe_subscription_id, status, created_at) " +
                "VALUES (?, ?, 'pro', 2500, 'active', 0, ?, ?, 'active', ?) " +
                "ON CONFLICT(license_key) DO UPDATE SET subscription_status='active', status='active', stripe_customer_id=excluded.stripe_customer_id, stripe_subscription_id=excluded.stripe_subscription_id"
            )
              .bind(key, email, String(obj.customer || ""), String(obj.subscription || ""), now)
              .run();
          }
          return jsonResp({ received: true, license_key: key });
        }
        if (env.DB && evt.type === "customer.subscription.deleted") {
          const subId = String(evt.data?.object?.id || "");
          if (subId) {
            await env.DB.prepare("UPDATE licenses SET subscription_status = 'inactive' WHERE stripe_subscription_id = ?")
              .bind(subId)
              .run();
          }
        }
        return jsonResp({ received: true });
      }

      // --- Hosted Lightweight Studio Backend (D1 Cloud Projects & Jobs) ---
      if (request.method === "GET" && path === "/api/cloud/projects") {
        if (!env.DB) return jsonResp({ projects: [], d1_bound: false });
        const key = getLicenseHeader(request) || "FREE";
        const rows = await env.DB.prepare(
          "SELECT id, name, description, created_at, updated_at FROM cloud_projects WHERE license_key = ? ORDER BY updated_at DESC LIMIT 100"
        )
          .bind(key)
          .all();
        return jsonResp({ projects: rows.results || [], d1_bound: true });
      }

      if (request.method === "POST" && path === "/api/cloud/projects") {
        if (!env.DB) return jsonResp({ error: "D1 database not bound" }, 503);
        const body = await request.json().catch(() => ({}));
        const key = getLicenseHeader(request) || "FREE";
        const id = crypto.randomUUID();
        const name = String(body.name || "Untitled Bolu Cinema").slice(0, 140);
        const desc = String(body.description || "").slice(0, 1000);
        const now = new Date().toISOString();
        await env.DB.prepare(
          "INSERT INTO cloud_projects (id, license_key, name, description, created_at, updated_at) VALUES (?, ?, ?, ?, ?, ?)"
        )
          .bind(id, key, name, desc, now, now)
          .run();
        return jsonResp({ id, name, description: desc, created_at: now, updated_at: now }, 201);
      }

      if (request.method === "GET" && path === "/api/cloud/jobs") {
        if (!env.DB) return jsonResp({ jobs: [], d1_bound: false });
        const key = getLicenseHeader(request) || "FREE";
        const rows = await env.DB.prepare(
          "SELECT id, project_id, kind, prompt, duration_sec, cost_cents, status, created_at FROM cloud_jobs WHERE license_key = ? ORDER BY created_at DESC LIMIT 100"
        )
          .bind(key)
          .all();
        return jsonResp({ jobs: rows.results || [], d1_bound: true });
      }

      if (request.method === "POST" && path === "/v1/license/verify") {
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

          const auth = await authorizeAndChargeVideo(request, env, clipDur, modelName, safeRes);
          if (!auth.ok) return jsonResp({ error: auth.error }, auth.status);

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
          const auth = await authorizeAndChargeVideo(request, env, Number(body.duration_sec ?? body.duration ?? 5), "bolu_gpu_upstream", "480P");
          if (!auth.ok) return jsonResp({ error: auth.error }, auth.status);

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

      // --- FREE Tier Endpoints (Sunny Voice, AI Pictures, AI Scene Director & 3D Choreographer) ---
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
