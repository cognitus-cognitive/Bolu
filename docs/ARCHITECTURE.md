# Bolu Engine Architecture

Bolu combines a high-performance **C++17** 2D/3D engine core (derived from Godot 4.7.2) with a **compiled, stripped Rust security & memory layer** and **AXIM-OS** vendor-neutral GPU compute/graphics.

## 1. Module Layout

| Path | Language | Responsibility |
| :--- | :--- | :--- |
| `main/main.cpp` | C++17 | Hard startup invocation of `axim_gate_verify_runtime()` in both `Main::setup()` and `Main::test_setup()` before any subsystem initializes |
| `modules/axim_os/rust_gate/` | Rust | Fat-LTO, stripped `staticlib` (`libbolu_axim_gate.a`) implementing runtime verification, Keygen.sh/seal licensing, anti-CUDA blocking, and SIMD NPC vector memory |
| `modules/axim_os/axim_runtime.*` | C++17 | `AximRuntime` singleton exposing AXIM-OS GPU vector compute (`axim_gpu_*`) and zero-copy shared compute-to-render buffers (`axim_gfx_*`) |
| `modules/axim_os/axim_npc_memory.*` | C++17 | `AximNPCMemory` class exposing crash-resilient, tenant-isolated persistent NPC vector memory |
| `modules/axim_os/axim_asset_pipeline.*` | C++17 | `AximAssetPipeline` singleton for Aseprite, GIMP, Houdini, DAW audio, and Tiled/LDtk level inspection |

## 2. Scripting & Native API Reference

### `AximRuntime` (Singleton)
- `is_verified() -> bool` — Returns `true` only after the compiled Rust gate passes.
- `get_status_banner() -> String` — Human-readable AXIM-OS runtime verification banner.
- `get_gfx_backend_name() -> String` — Active AXIM graphics backend (`Vulkan`, `Metal`, or `DX12`).
- `get_gfx_device_name() -> String` — Active GPU device backing shared compute + graphics.
- `get_gpu_backend_name() -> String` — Active AXIM compute backend.
- `init_gfx(width: int, height: int) -> bool` — Initializes an offscreen AXIM-OS RGBA8 render target.
- `render_frame_rgba8(vertices: PackedFloat32Array, r, g, b, a) -> PackedByteArray` — Renders interleaved `(x, y, r, g, b)` vertices directly via AXIM-OS GPU pipeline.
- `shared_alloc(bytes) -> int` / `shared_upload(handle, data)` / `shared_download(handle, bytes)` / `compute_into(handle, shader_path, groups)` / `shared_free(handle)` — Zero-copy GPU buffers shared between AXIM compute shaders and rendering with zero host round-trips and zero CUDA interop.
- `gpu_add(a: PackedFloat32Array, b: PackedFloat32Array) -> PackedFloat32Array`
- `gpu_mul(a: PackedFloat32Array, b: PackedFloat32Array) -> PackedFloat32Array`

### `AximNPCMemory` (RefCounted)
- `open(storage_path: String) -> bool` — Opens or creates an atomic persistent JSON vector store.
- `store(npc_id: String, text: String, embedding: PackedFloat32Array) -> int` — Stores an episodic memory isolated to `npc_id` using atomic write-and-rename commits.
- `search_json(npc_id: String, query_embedding: PackedFloat32Array, top_k: int = 5) -> String` — Ranks memories strictly within `npc_id` by cosine similarity.
- `close()` — Releases the native Rust handle.

### `AximAssetPipeline` (Singleton)
- `inspect_asset(path: String) -> Dictionary` — Auto-detects Aseprite, GIMP, Houdini/3D, DAW audio, or Tiled/LDtk level manifests.
- `inspect_aseprite(path: String) -> Dictionary` — Parses Aseprite `0xA5E0` binary headers (dimensions, frame count, bpp).
- `inspect_gimp_xcf(path: String) -> Dictionary` — Parses GIMP `gimp xcf ` big-endian binary headers (version, dimensions, color mode).
- `load_level_manifest(path: String) -> Dictionary` — Parses Tiled (`.tmj`) and LDtk (`.ldtk`/`.json`) level manifests.
- `get_supported_pipeline() -> Dictionary` — Returns full supported studio tool summary.
