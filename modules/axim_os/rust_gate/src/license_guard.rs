//! Native Compiled License Enforcement Guard (Keygen.sh) for Bolu Engine
//! Copyright (c) 2026 Cognitus Lab. All Rights Reserved.
//!
//! Aligned with AXIM OS (`axim_compiler/orchestrator/src/license_guard.rs`)
//! so one AXIM Suite license unlocks AXIM OS, AXIM Memory SDK, and Bolu Engine.

use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::fs;
use std::path::PathBuf;
use std::sync::{Mutex, OnceLock};
use std::time::{Duration, SystemTime, UNIX_EPOCH};

const KEYGEN_VALIDATE_URL: &str =
    "https://api.keygen.sh/v1/accounts/31ce5571-5dea-4960-8109-4649b28794f2/licenses/actions/validate-key";
const KEYGEN_ENV: &str = "Axim";
const SEAL_TTL_SECS: u64 = 86_400; // 24h cryptographically sealed offline grace period
const PROCESS_CACHE_TTL_SECS: u64 = 3_600; // 1h in-process fast-path

// Derived binary seal key (matches AXIM-OS license_guard.rs)
const SEAL_MASK_A: [u8; 16] = [
    0x73, 0x19, 0xC4, 0x5A, 0x8E, 0x2B, 0xF1, 0x0D,
    0x66, 0xA3, 0x4C, 0xD8, 0x17, 0x9E, 0x35, 0xB2,
];
const SEAL_MASK_B: [u8; 16] = [
    0x32, 0x61, 0xAD, 0x37, 0xDF, 0x74, 0x83, 0x61,
    0x0F, 0xC6, 0x2F, 0xB5, 0x7A, 0xF1, 0x5D, 0xDF,
];

#[derive(Debug, Deserialize)]
struct CachedLicenseJson {
    key: Option<String>,
    fingerprint: Option<String>,
}

#[derive(Debug, Serialize, Deserialize)]
struct NativeSeal {
    key: String,
    fingerprint: String,
    ts: u64,
    sig: String,
}

static VERIFIED_CACHE: OnceLock<Mutex<Option<(String, u64)>>> = OnceLock::new();

fn now_secs() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_secs()
}

pub fn axim_dir() -> Option<PathBuf> {
    let home = std::env::var_os("HOME")
        .or_else(|| std::env::var_os("USERPROFILE"))
        .map(PathBuf::from)?;
    Some(home.join(".axim"))
}

fn license_json_path() -> Option<PathBuf> {
    axim_dir().map(|d| d.join("license.json"))
}

fn native_seal_path() -> Option<PathBuf> {
    axim_dir().map(|d| d.join("license.seal"))
}

fn native_machine_fingerprint() -> String {
    let host = std::env::var("HOSTNAME")
        .or_else(|_| std::env::var("COMPUTERNAME"))
        .unwrap_or_else(|_| "unknown-host".to_string());
    let raw = format!(
        "{}:{}:{}",
        host,
        std::env::consts::OS,
        std::env::consts::ARCH
    );
    let mut hasher = Sha256::new();
    hasher.update(raw.as_bytes());
    let digest = hasher.finalize();
    let hex_str = to_hex(&digest);
    hex_str[..32].to_string()
}

fn to_hex(bytes: &[u8]) -> String {
    const HEX: &[u8; 16] = b"0123456789abcdef";
    let mut out = String::with_capacity(bytes.len() * 2);
    for &b in bytes {
        out.push(HEX[(b >> 4) as usize] as char);
        out.push(HEX[(b & 0x0f) as usize] as char);
    }
    out
}

fn compute_seal_sig(key: &str, fingerprint: &str, ts: u64) -> String {
    let mut secret = [0u8; 16];
    for i in 0..16 {
        secret[i] = SEAL_MASK_A[i] ^ SEAL_MASK_B[i];
    }
    let mut hasher = Sha256::new();
    hasher.update(secret);
    hasher.update(b"::axim-seal-v1::");
    hasher.update(key.as_bytes());
    hasher.update(b"|");
    hasher.update(fingerprint.as_bytes());
    hasher.update(b"|");
    hasher.update(ts.to_string().as_bytes());
    hasher.update(secret);
    to_hex(&hasher.finalize())
}

fn read_valid_seal(expected_key: &str, expected_fp: &str) -> bool {
    let path = match native_seal_path() {
        Some(p) => p,
        None => return false,
    };
    let content = match fs::read_to_string(path) {
        Ok(c) => c,
        Err(_) => return false,
    };
    let seal: NativeSeal = match serde_json::from_str(&content) {
        Ok(s) => s,
        Err(_) => return false,
    };
    if seal.key != expected_key || seal.fingerprint != expected_fp {
        return false;
    }
    let now = now_secs();
    if now < seal.ts || now.saturating_sub(seal.ts) > SEAL_TTL_SECS {
        return false;
    }
    let expected_sig = compute_seal_sig(&seal.key, &seal.fingerprint, seal.ts);
    seal.sig == expected_sig
}

fn write_seal(key: &str, fingerprint: &str) {
    if let Some(dir) = axim_dir() {
        let _ = fs::create_dir_all(&dir);
        let ts = now_secs();
        let sig = compute_seal_sig(key, fingerprint, ts);
        let seal = NativeSeal {
            key: key.to_string(),
            fingerprint: fingerprint.to_string(),
            ts,
            sig,
        };
        if let Ok(json) = serde_json::to_string(&seal) {
            let _ = fs::write(dir.join("license.seal"), json);
        }
    }
}

fn resolve_key_and_fingerprint() -> Option<(String, String)> {
    let env_key = std::env::var("AXIM_LICENSE_KEY")
        .ok()
        .map(|s| s.trim().to_string())
        .filter(|s| !s.is_empty());

    let cached: Option<CachedLicenseJson> = license_json_path()
        .and_then(|p| fs::read_to_string(p).ok())
        .and_then(|s| serde_json::from_str(&s).ok());

    let key = env_key.or_else(|| {
        cached
            .as_ref()
            .and_then(|c| c.key.as_ref())
            .map(|s| s.trim().to_string())
            .filter(|s| !s.is_empty())
    })?;

    let fp = cached
        .and_then(|c| c.fingerprint)
        .map(|s| s.trim().to_string())
        .filter(|s| !s.is_empty())
        .unwrap_or_else(native_machine_fingerprint);

    Some((key, fp))
}

fn format_paywall_error(product_name: &str, reason: &str) -> String {
    format!(
        "\n====================================================================\n\
         {product_name} requires an active AXIM-OS runtime and license.\n\
         Status: {reason}\n\
         \n\
         Install AXIM-OS:\n\
           pip install axim-os\n\
         \n\
         One-time license key (works for AXIM-OS, AXIM Memory SDK & Bolu):\n\
           https://square.link/u/Y59XE1aL\n\
         \n\
         Activate your key:\n\
           python3 -m axim auth activate <YOUR_LICENSE_KEY>\n\
         ===================================================================="
    )
}

pub fn ensure_licensed(product_name: &str) -> Result<(), String> {
    let (key, fp) = resolve_key_and_fingerprint()
        .ok_or_else(|| format_paywall_error(product_name, "NO_AXIM_LICENSE_KEY"))?;

    let cache_id = format!("{}|{}", key, fp);
    let now = now_secs();

    let lock = VERIFIED_CACHE.get_or_init(|| Mutex::new(None));
    if let Ok(guard) = lock.lock() {
        if let Some((ref cached_id, ts)) = *guard {
            if cached_id == &cache_id && now.saturating_sub(ts) < PROCESS_CACHE_TTL_SECS {
                return Ok(());
            }
        }
    }

    if read_valid_seal(&key, &fp) {
        if let Ok(mut guard) = lock.lock() {
            *guard = Some((cache_id, now));
        }
        return Ok(());
    }

    let agent = ureq::AgentBuilder::new()
        .timeout(Duration::from_secs(10))
        .build();

    let payload = serde_json::json!({
        "meta": {
            "key": key,
            "scope": {
                "fingerprint": fp
            }
        }
    });

    let resp = agent
        .post(KEYGEN_VALIDATE_URL)
        .set("Content-Type", "application/vnd.api+json")
        .set("Accept", "application/vnd.api+json")
        .set("Keygen-Version", "1.8")
        .set("Keygen-Environment", KEYGEN_ENV)
        .send_json(payload);

    let json_val: serde_json::Value = match resp {
        Ok(r) => r
            .into_json()
            .map_err(|_| format_paywall_error(product_name, "INVALID_KEYGEN_RESPONSE"))?,
        Err(ureq::Error::Status(_, r)) => r
            .into_json()
            .unwrap_or_else(|_| serde_json::json!({"meta": {"valid": false, "code": "UNAUTHORIZED"}})),
        Err(_) => {
            return Err(format_paywall_error(
                product_name,
                "NETWORK_ERROR (could not reach Keygen.sh)",
            ));
        }
    };

    let meta = json_val.get("meta");
    let is_valid = meta
        .and_then(|m| m.get("valid"))
        .and_then(|v| v.as_bool())
        .unwrap_or(false);

    if is_valid {
        write_seal(&key, &fp);
        if let Ok(mut guard) = lock.lock() {
            *guard = Some((cache_id, now));
        }
        Ok(())
    } else {
        let code = meta
            .and_then(|m| m.get("code"))
            .and_then(|c| c.as_str())
            .unwrap_or("INVALID");
        Err(format_paywall_error(product_name, code))
    }
}
