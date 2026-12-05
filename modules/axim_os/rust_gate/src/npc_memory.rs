//! Persistent Agent / NPC Vector Memory Store (Axim-Memory-SDK compatible)
//! Copyright (c) 2026 Cognitus Lab. All Rights Reserved.
//!
//! Provides crash-resilient atomic persistence, tenant isolation by `npc_id`,
//! and fast cosine-similarity recall compiled into native stripped Rust.

use serde::{Deserialize, Serialize};
use std::collections::HashMap;
use std::fs;
use std::path::PathBuf;
use std::sync::atomic::{AtomicU64, Ordering};
use std::sync::{Mutex, OnceLock};
use std::time::{SystemTime, UNIX_EPOCH};

#[derive(Debug, Clone, Serialize, Deserialize)]
struct MemoryRecord {
    npc_id: String,
    text: String,
    embedding: Vec<f32>,
    ts: u64,
}

#[derive(Debug, Default, Serialize, Deserialize)]
struct MemoryStoreFile {
    records: Vec<MemoryRecord>,
}

struct MemoryInstance {
    path: PathBuf,
    data: MemoryStoreFile,
}

static NEXT_HANDLE: AtomicU64 = AtomicU64::new(1);
static INSTANCES: OnceLock<Mutex<HashMap<u64, MemoryInstance>>> = OnceLock::new();

fn registry() -> &'static Mutex<HashMap<u64, MemoryInstance>> {
    INSTANCES.get_or_init(|| Mutex::new(HashMap::new()))
}

fn now_secs() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_secs()
}

fn atomic_save(path: &PathBuf, data: &MemoryStoreFile) -> Result<(), String> {
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent).map_err(|e| e.to_string())?;
    }
    let tmp = path.with_extension("axim_tmp");
    let json = serde_json::to_string(data).map_err(|e| e.to_string())?;
    fs::write(&tmp, json).map_err(|e| e.to_string())?;
    fs::rename(&tmp, path).map_err(|e| e.to_string())?;
    Ok(())
}

fn cosine_sim(a: &[f32], b: &[f32]) -> f32 {
    if a.is_empty() || a.len() != b.len() {
        return 0.0;
    }
    let mut dot = 0.0f32;
    let mut na = 0.0f32;
    let mut nb = 0.0f32;
    for i in 0..a.len() {
        dot += a[i] * b[i];
        na += a[i] * a[i];
        nb += b[i] * b[i];
    }
    let denom = (na.sqrt()) * (nb.sqrt());
    if denom > 1e-8 {
        dot / denom
    } else {
        0.0
    }
}

pub fn open_store(path_str: &str) -> u64 {
    let path = PathBuf::from(path_str);
    let data = fs::read_to_string(&path)
        .ok()
        .and_then(|s| serde_json::from_str::<MemoryStoreFile>(&s).ok())
        .unwrap_or_default();

    let handle = NEXT_HANDLE.fetch_add(1, Ordering::SeqCst);
    if let Ok(mut map) = registry().lock() {
        map.insert(handle, MemoryInstance { path, data });
    }
    handle
}

pub fn store_memory(handle: u64, npc_id: &str, text: &str, emb: &[f32]) -> Result<(), String> {
    let mut map = registry().lock().map_err(|_| "lock poisoned".to_string())?;
    let inst = map.get_mut(&handle).ok_or_else(|| "invalid handle".to_string())?;
    inst.data.records.push(MemoryRecord {
        npc_id: npc_id.to_string(),
        text: text.to_string(),
        embedding: emb.to_vec(),
        ts: now_secs(),
    });
    atomic_save(&inst.path, &inst.data)
}

pub fn search_memory(
    handle: u64,
    npc_id: &str,
    query_emb: &[f32],
    top_k: usize,
) -> Result<String, String> {
    let map = registry().lock().map_err(|_| "lock poisoned".to_string())?;
    let inst = map.get(&handle).ok_or_else(|| "invalid handle".to_string())?;

    let mut scored: Vec<(f32, &MemoryRecord)> = inst
        .data
        .records
        .iter()
        .filter(|r| r.npc_id == npc_id)
        .map(|r| (cosine_sim(query_emb, &r.embedding), r))
        .collect();

    scored.sort_by(|a, b| b.0.partial_cmp(&a.0).unwrap_or(std::cmp::Ordering::Equal));
    scored.truncate(top_k.max(1));

    let results: Vec<serde_json::Value> = scored
        .into_iter()
        .map(|(score, r)| {
            serde_json::json!({
                "npc_id": r.npc_id,
                "text": r.text,
                "score": score,
                "ts": r.ts
            })
        })
        .collect();

    serde_json::to_string(&results).map_err(|e| e.to_string())
}

pub fn close_store(handle: u64) {
    if let Ok(mut map) = registry().lock() {
        map.remove(&handle);
    }
}
