#ifndef BOLU_AXIM_GATE_H
#define BOLU_AXIM_GATE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AXIM_GATE_OK                 = 0,
    AXIM_GATE_ERR_NO_RUNTIME     = 1,
    AXIM_GATE_ERR_LICENSE        = 2,
    AXIM_GATE_ERR_CUDA_BLOCKED   = 3,
    AXIM_GATE_ERR_INTEGRITY      = 4,
} axim_gate_status_t;

/*
 * Hard startup gate called in Bolu's main() and RenderingDevice init.
 * Verifies:
 *   1. No CUDA bypass / unauthorized runtime override.
 *   2. Active AXIM-OS native runtime library (libaxim_gfx / libaxim_gpu / libaxim_metal)
 *      with valid exported C ABI symbols.
 *   3. Valid AXIM-OS one-time license key (native ~/.axim/license.seal or Keygen.sh).
 *
 * Writes a diagnostic or verified status message into `out_msg`.
 * Returns AXIM_GATE_OK (0) only when all checks pass.
 */
int32_t axim_gate_verify_runtime(
    const char *product_name,
    char *out_msg,
    size_t out_msg_cap
);

/*
 * Returns 1 if axim_gate_verify_runtime has succeeded in this process, else 0.
 */
int32_t axim_gate_is_verified(void);

/*
 * Resolves the discovered AXIM-OS native library path (e.g. libaxim_gfx.dylib)
 * into `out_path`. Returns 0 on success.
 */
int32_t axim_gate_get_gfx_lib_path(char *out_path, size_t out_cap);
int32_t axim_gate_get_gpu_lib_path(char *out_path, size_t out_cap);

/*
 * ── Persistent Agent / NPC Memory (Axim-Memory-SDK compatible Rust core) ──
 */
uint64_t axim_mem_open(const char *storage_path);
int32_t axim_mem_store(
    uint64_t handle,
    const char *npc_id,
    const char *text,
    const float *embedding,
    size_t dim
);
int32_t axim_mem_search(
    uint64_t handle,
    const char *npc_id,
    const float *query_emb,
    size_t dim,
    uint32_t top_k,
    char *out_json,
    size_t out_cap
);
void axim_mem_close(uint64_t handle);

#ifdef __cplusplus
}
#endif

#endif /* BOLU_AXIM_GATE_H */
