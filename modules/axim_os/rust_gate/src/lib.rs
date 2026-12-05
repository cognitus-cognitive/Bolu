//! Bolu Engine — AXIM-OS Native Rust Security Gate & Runtime Verifier
//! Copyright (c) 2026 Cognitus Lab. All Rights Reserved.
//!
//! Enforces that Bolu Engine (both Editor and Exported Games) can ONLY execute
//! on a licensed AXIM-OS installation with verified native AXIM runtime binaries.
//! CUDA-only execution and unauthorized bypasses are strictly blocked.

mod license_guard;
mod npc_memory;

use libloading::Library;
use std::ffi::{CStr, CString};
use std::os::raw::{c_char, c_int};
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Mutex, OnceLock};

const AXIM_GATE_OK: i32 = 0;
const AXIM_GATE_ERR_NO_RUNTIME: i32 = 1;
const AXIM_GATE_ERR_LICENSE: i32 = 2;
const AXIM_GATE_ERR_CUDA_BLOCKED: i32 = 3;

static GATE_VERIFIED: AtomicBool = AtomicBool::new(false);
static DISCOVERED_GFX_LIB: OnceLock<Mutex<Option<String>>> = OnceLock::new();
static DISCOVERED_GPU_LIB: OnceLock<Mutex<Option<String>>> = OnceLock::new();

fn write_c_buf(msg: &str, out: *mut c_char, cap: usize) {
    if out.is_null() || cap == 0 {
        return;
    }
    let bytes = msg.as_bytes();
    let copy_len = bytes.len().min(cap - 1);
    unsafe {
        std::ptr::copy_nonoverlapping(bytes.as_ptr(), out as *mut u8, copy_len);
        *out.add(copy_len) = 0;
    }
}

fn dylib_names(stem: &str) -> Vec<String> {
    #[cfg(target_os = "macos")]
    {
        vec![format!("lib{}.dylib", stem)]
    }
    #[cfg(target_os = "windows")]
    {
        vec![format!("{}.dll", stem), format!("lib{}.dll", stem)]
    }
    #[cfg(all(not(target_os = "macos"), not(target_os = "windows")))]
    {
        vec![format!("lib{}.so", stem)]
    }
}

fn candidate_runtime_dirs() -> Vec<PathBuf> {
    let mut dirs = Vec::new();

    // 1. Explicit AXIM_RUNTIME_DIR
    if let Ok(dir) = std::env::var("AXIM_RUNTIME_DIR") {
        if !dir.trim().is_empty() {
            dirs.push(PathBuf::from(dir));
        }
    }

    // 2. ~/.axim/lib and ~/.axim/runtime
    if let Some(axim_home) = license_guard::axim_dir() {
        dirs.push(axim_home.join("lib"));
        dirs.push(axim_home.join("runtime"));
    }

    // 3. Adjacent to the Bolu executable (bundled AXIM runtime)
    if let Ok(exe) = std::env::current_exe() {
        if let Some(parent) = exe.parent() {
            dirs.push(parent.to_path_buf());
            dirs.push(parent.join("axim_runtime"));
            dirs.push(parent.join("../Resources/axim_runtime"));
        }
    }

    // 4. Local AXIM-OS developer/source checkout paths
    if let Some(home) = std::env::var_os("HOME").map(PathBuf::from) {
        let desktop_axim = home.join("Desktop/AximOS/axim_compiler");
        dirs.push(desktop_axim.join("graphics/build"));
        dirs.push(desktop_axim.join("graphics/build-vk"));
        dirs.push(desktop_axim.join("backend_gpu/build"));
        dirs.push(desktop_axim.join("backend_gpu/build-vk"));
    }

    // 5. Standard system library paths
    dirs.push(PathBuf::from("/usr/local/lib/axim"));
    dirs.push(PathBuf::from("/opt/axim/lib"));

    dirs
}

fn probe_library(stems: &[&str], required_symbol: &[u8]) -> Option<PathBuf> {
    let dirs = candidate_runtime_dirs();
    for dir in dirs {
        for stem in stems {
            for fname in dylib_names(stem) {
                let candidate = dir.join(&fname);
                if candidate.is_file() && verify_dylib_symbol(&candidate, required_symbol) {
                    return Some(candidate);
                }
            }
        }
    }
    None
}

fn verify_dylib_symbol(path: &Path, symbol: &[u8]) -> bool {
    unsafe {
        let lib = match Library::new(path) {
            Ok(l) => l,
            Err(_) => return false,
        };
        let sym: Result<libloading::Symbol<unsafe extern "C" fn() -> c_int>, _> =
            lib.get(symbol);
        sym.is_ok()
    }
}

fn is_cuda_bypass_requested() -> bool {
    if let Ok(v) = std::env::var("AXIM_FORCE_CUDA") {
        if v == "1" || v.eq_ignore_ascii_case("true") {
            return true;
        }
    }
    if let Ok(v) = std::env::var("BOLU_BYPASS_AXIM") {
        if !v.is_empty() {
            return true;
        }
    }
    false
}

#[no_mangle]
pub extern "C" fn axim_gate_verify_runtime(
    product_name: *const c_char,
    out_msg: *mut c_char,
    out_msg_cap: usize,
) -> i32 {
    let product = if product_name.is_null() {
        "Bolu Engine (AXIM-OS Exclusive)"
    } else {
        unsafe { CStr::from_ptr(product_name) }
            .to_str()
            .unwrap_or("Bolu Engine (AXIM-OS Exclusive)")
    };

    // 1. Block explicit CUDA or bypass attempts
    if is_cuda_bypass_requested() {
        GATE_VERIFIED.store(false, Ordering::SeqCst);
        write_c_buf(
            "BLOCKED: Bolu Engine is AXIM-OS exclusive. CUDA execution and AXIM bypasses are strictly prohibited.",
            out_msg,
            out_msg_cap,
        );
        return AXIM_GATE_ERR_CUDA_BLOCKED;
    }

    // 2. Verify AXIM-OS native runtime libraries & exported C ABI symbols
    let gfx_lib = probe_library(&["axim_gfx"], b"axim_gfx_api\0");
    let gpu_lib = probe_library(&["axim_gpu", "axim_metal"], b"axim_gpu_api\0")
        .or_else(|| probe_library(&["axim_metal"], b"axim_metal_init\0"));

    if gfx_lib.is_none() && gpu_lib.is_none() {
        GATE_VERIFIED.store(false, Ordering::SeqCst);
        write_c_buf(
            "BLOCKED: AXIM-OS native runtime not detected on this system.\n\
             Bolu Engine cannot run without AXIM-OS (including on CUDA GPUs).\n\
             Install AXIM-OS via `pip install axim-os` or set AXIM_RUNTIME_DIR.",
            out_msg,
            out_msg_cap,
        );
        return AXIM_GATE_ERR_NO_RUNTIME;
    }

    // 3. Verify AXIM-OS license via native compiled Keygen.sh / seal guard
    if let Err(err_msg) = license_guard::ensure_licensed(product) {
        GATE_VERIFIED.store(false, Ordering::SeqCst);
        write_c_buf(&err_msg, out_msg, out_msg_cap);
        return AXIM_GATE_ERR_LICENSE;
    }

    // Cache discovered runtime paths
    if let Some(ref p) = gfx_lib {
        if let Ok(mut guard) = DISCOVERED_GFX_LIB.get_or_init(|| Mutex::new(None)).lock() {
            *guard = Some(p.to_string_lossy().to_string());
        }
    }
    if let Some(ref p) = gpu_lib {
        if let Ok(mut guard) = DISCOVERED_GPU_LIB.get_or_init(|| Mutex::new(None)).lock() {
            *guard = Some(p.to_string_lossy().to_string());
        }
    }

    GATE_VERIFIED.store(true, Ordering::SeqCst);
    let ok_msg = format!(
        "AXIM-OS Verified [{}] | gfx={} | gpu={}",
        product,
        gfx_lib
            .as_ref()
            .map(|p| p.display().to_string())
            .unwrap_or_else(|| "none".to_string()),
        gpu_lib
            .as_ref()
            .map(|p| p.display().to_string())
            .unwrap_or_else(|| "none".to_string()),
    );
    write_c_buf(&ok_msg, out_msg, out_msg_cap);
    AXIM_GATE_OK
}

#[no_mangle]
pub extern "C" fn axim_gate_is_verified() -> i32 {
    if GATE_VERIFIED.load(Ordering::SeqCst) {
        1
    } else {
        0
    }
}

#[no_mangle]
pub extern "C" fn axim_gate_get_gfx_lib_path(out_path: *mut c_char, out_cap: usize) -> i32 {
    if let Some(lock) = DISCOVERED_GFX_LIB.get() {
        if let Ok(guard) = lock.lock() {
            if let Some(ref p) = *guard {
                write_c_buf(p, out_path, out_cap);
                return 0;
            }
        }
    }
    -1
}

#[no_mangle]
pub extern "C" fn axim_gate_get_gpu_lib_path(out_path: *mut c_char, out_cap: usize) -> i32 {
    if let Some(lock) = DISCOVERED_GPU_LIB.get() {
        if let Ok(guard) = lock.lock() {
            if let Some(ref p) = *guard {
                write_c_buf(p, out_path, out_cap);
                return 0;
            }
        }
    }
    -1
}

#[no_mangle]
pub extern "C" fn axim_mem_open(storage_path: *const c_char) -> u64 {
    if !GATE_VERIFIED.load(Ordering::SeqCst) || storage_path.is_null() {
        return 0;
    }
    let path_str = match unsafe { CStr::from_ptr(storage_path) }.to_str() {
        Ok(s) => s,
        Err(_) => return 0,
    };
    npc_memory::open_store(path_str)
}

#[no_mangle]
pub extern "C" fn axim_mem_store(
    handle: u64,
    npc_id: *const c_char,
    text: *const c_char,
    embedding: *const f32,
    dim: usize,
) -> i32 {
    if !GATE_VERIFIED.load(Ordering::SeqCst)
        || npc_id.is_null()
        || text.is_null()
        || embedding.is_null()
        || dim == 0
    {
        return -1;
    }
    let npc = match unsafe { CStr::from_ptr(npc_id) }.to_str() {
        Ok(s) => s,
        Err(_) => return -2,
    };
    let txt = match unsafe { CStr::from_ptr(text) }.to_str() {
        Ok(s) => s,
        Err(_) => return -3,
    };
    let slice = unsafe { std::slice::from_raw_parts(embedding, dim) };
    match npc_memory::store_memory(handle, npc, txt, slice) {
        Ok(()) => 0,
        Err(_) => -4,
    }
}

#[no_mangle]
pub extern "C" fn axim_mem_search(
    handle: u64,
    npc_id: *const c_char,
    query_emb: *const f32,
    dim: usize,
    top_k: u32,
    out_json: *mut c_char,
    out_cap: usize,
) -> i32 {
    if !GATE_VERIFIED.load(Ordering::SeqCst)
        || npc_id.is_null()
        || query_emb.is_null()
        || dim == 0
    {
        return -1;
    }
    let npc = match unsafe { CStr::from_ptr(npc_id) }.to_str() {
        Ok(s) => s,
        Err(_) => return -2,
    };
    let slice = unsafe { std::slice::from_raw_parts(query_emb, dim) };
    match npc_memory::search_memory(handle, npc, slice, top_k as usize) {
        Ok(json) => {
            if let Ok(cstr) = CString::new(json) {
                write_c_buf(cstr.to_str().unwrap_or("[]"), out_json, out_cap);
                0
            } else {
                -5
            }
        }
        Err(_) => -4,
    }
}

#[no_mangle]
pub extern "C" fn axim_mem_close(handle: u64) {
    npc_memory::close_store(handle);
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::ffi::CString;

    #[test]
    fn test_cuda_bypass_is_blocked() {
        std::env::set_var("AXIM_FORCE_CUDA", "1");
        let product = CString::new("Bolu Test").unwrap();
        let mut msg = vec![0u8; 512];
        let rc = axim_gate_verify_runtime(
            product.as_ptr(),
            msg.as_mut_ptr() as *mut c_char,
            msg.len(),
        );
        std::env::remove_var("AXIM_FORCE_CUDA");
        assert_eq!(rc, AXIM_GATE_ERR_CUDA_BLOCKED);
        assert_eq!(axim_gate_is_verified(), 0);
    }

    #[test]
    fn test_npc_memory_isolation_ranking_and_persistence() {
        let tmp_path = std::env::temp_dir().join("bolu_rust_unit_test_npc_mem.json");
        let _ = std::fs::remove_file(&tmp_path);
        let path_str = tmp_path.to_str().unwrap();

        let h = npc_memory::open_store(path_str);
        assert!(h > 0);

        npc_memory::store_memory(h, "sentinel_alpha", "Player dodged left", &[1.0, 0.0, 0.0, 0.0])
            .unwrap();
        npc_memory::store_memory(h, "sentinel_alpha", "Player dashed forward", &[0.0, 1.0, 0.0, 0.0])
            .unwrap();
        npc_memory::store_memory(h, "merchant_beta", "Secret merchant ledger", &[1.0, 0.0, 0.0, 0.0])
            .unwrap();

        let json_str = npc_memory::search_memory(h, "sentinel_alpha", &[0.95, 0.05, 0.0, 0.0], 2).unwrap();
        let parsed: serde_json::Value = serde_json::from_str(&json_str).unwrap();
        let arr = parsed.as_array().unwrap();
        assert_eq!(arr.len(), 2);
        assert_eq!(arr[0]["text"], "Player dodged left");
        // Verify strict tenant isolation: merchant_beta record must never appear
        for item in arr {
            assert_eq!(item["npc_id"], "sentinel_alpha");
        }
        npc_memory::close_store(h);

        // Reload from disk and verify atomic persistence survived close
        let h2 = npc_memory::open_store(path_str);
        let json_str2 = npc_memory::search_memory(h2, "sentinel_alpha", &[0.0, 1.0, 0.0, 0.0], 1).unwrap();
        let parsed2: serde_json::Value = serde_json::from_str(&json_str2).unwrap();
        assert_eq!(parsed2[0]["text"], "Player dashed forward");
        npc_memory::close_store(h2);
        let _ = std::fs::remove_file(&tmp_path);
    }
}
