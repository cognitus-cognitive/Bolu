# AXIM-OS Security & Exclusivity Gate

Bolu Engine enforces **hard AXIM-OS exclusivity** across both the **Editor** and **all exported games**.

## Enforcement Flow

1. **Compile-Time Integration**: `modules/axim_os/SCsub` compiles `modules/axim_os/rust_gate/` with:
   - `opt-level = 3`
   - `lto = "fat"`
   - `codegen-units = 1`
   - `panic = "abort"`
   - `strip = true`
   and statically links `libbolu_axim_gate.a` directly into the engine executable.
2. **Pre-Subsystem Startup Lock**: `main/main.cpp` invokes `axim_gate_verify_runtime()` immediately after `OS::get_singleton()->initialize()` and before `Engine`, `DisplayServer`, `RenderingDevice`, or scripting subsystems are created.
3. **Three-Stage Verification**:
   - **Stage 1 — Anti-CUDA / Anti-Bypass Guard (`code = 3`)**: Immediately rejects `AXIM_FORCE_CUDA` and `BOLU_BYPASS_AXIM` overrides.
   - **Stage 2 — Native AXIM-OS Runtime Probe (`code = 1`)**: Dynamically locates `libaxim_gfx` / `libaxim_gpu` / `libaxim_metal` in `AXIM_RUNTIME_DIR`, `~/.axim/lib`, bundled `axim_runtime/`, or system paths, and verifies exported C ABI symbols (`axim_gfx_api`, `axim_gpu_api`, `axim_metal_init`).
   - **Stage 3 — AXIM Suite License Verification (`code = 2`)**: Validates the one-time AXIM Suite license via the cryptographically signed `~/.axim/license.seal` (24-hour offline grace window bound to machine fingerprint) or live HTTPS validation against Keygen.sh.

## Gate Exit Codes

| Code | Constant | Meaning |
| :---: | :--- | :--- |
| `0` | `AXIM_GATE_OK` | Verified AXIM-OS runtime and valid license — startup proceeds |
| `1` | `AXIM_GATE_ERR_NO_RUNTIME` | Native AXIM-OS runtime binaries not found or missing C ABI exports |
| `2` | `AXIM_GATE_ERR_LICENSE` | Missing, expired, or invalid AXIM-OS license key |
| `3` | `AXIM_GATE_ERR_CUDA_BLOCKED` | Explicit CUDA or bypass attempt detected and terminated |
| `4` | `AXIM_GATE_ERR_INTEGRITY` | Runtime integrity check failed |
