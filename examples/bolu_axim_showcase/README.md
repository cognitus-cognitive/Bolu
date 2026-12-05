# AXIM Sentinel: Memory Arena (Bolu Engine Showcase)

A playable 2D arena mini-game built for **Bolu Engine (AXIM-OS Exclusive)** demonstrating the entire integrated stack:

1. **Hard AXIM-OS Gate**: Verified at process launch by `libbolu_axim_gate.a`.
2. **AXIM-OS CUDA-Free GPU Compute (`AximRuntime`)**: Kinematic integration via `AximRuntime.gpu_add()` and native GPU status HUD (`Metal` / `Vulkan`).
3. **Persistent Rust SIMD NPC Memory (`AximNPCMemory`)**: The AI Sentinel records player collection patterns and queries cosine-ranked episodic memories across sessions (`user://sentinel_memory.json`) to switch into `INTERCEPT (Memory-Guided)` mode.
4. **External Level Pipeline (`AximAssetPipeline`)**: Loads `assets/levels/arena_01.ldtk.json` (LDtk format) at runtime.

## Running in Bolu Engine
```bash
AXIM_LICENSE_KEY=<YOUR_KEY> ../../bin/bolu.macos.editor.arm64 --path .
```

## Running the Headless AXIM-OS Simulation
```bash
python3 scripts/simulation_harness.py
```
This runs a 300-tick arena simulation, renders an offscreen GPU backdrop via `libaxim_gfx.dylib`, and updates `docs/assets/bolu_axim_showcase_preview.png` and `docs/assets/simulation_report.json`.
