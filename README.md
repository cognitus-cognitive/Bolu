# Bolu Engine

**2D & 3D Game and Interactive Creation Engine — Powered Exclusively by [AXIM-OS](https://pypi.org/project/axim-os/)**

[![Engine Core](https://img.shields.io/badge/Core-C%2B%2B17%20%2B%20Rust%20Security%20Gate-0B1020?style=flat-square)](docs/ARCHITECTURE.md)
[![Runtime](https://img.shields.io/badge/Runtime-AXIM--OS%20Exclusive-26F2B8?style=flat-square)](docs/AXIM_SECURITY_GATE.md)
[![CUDA](https://img.shields.io/badge/CUDA-Zero%20%28Blocked%29-FF486E?style=flat-square)](docs/AXIM_SECURITY_GATE.md)
[![Graphics](https://img.shields.io/badge/Graphics-Vulkan%20SPIR--V%20%7C%20Metal%20%7C%20DX12-3CA5FF?style=flat-square)](docs/ARCHITECTURE.md)
[![MCP BYOM](https://img.shields.io/badge/MCP-Bring%20Your%20Own%20Model%20%28No--Code%29-A855F7?style=flat-square)](docs/MCP_BYOM_GUIDE.md)

**Bolu Engine** is Cognitus Lab's customized 2D & 3D engine built on a C++ Godot 4.7.2 foundation, engineered for **maximum visual fidelity (C++)**, **compiled memory-safe enforcement & NPC intelligence (Rust)**, and **100% AXIM-OS exclusivity** across NVIDIA, AMD, Intel, and Apple Silicon — with **zero CUDA dependency**.

> **Hard AXIM-OS Exclusivity:** Both the **Bolu Editor** and **all exported Bolu games** link a stripped, fat-LTO Rust security gate (`libbolu_axim_gate.a`) directly into `Main::setup()`. Without an active, licensed **AXIM-OS** installation (`pip install axim-os`), Bolu cannot start on any machine — including CUDA GPUs.

---

## Live 3D Sample: *Reactor Core 3D* (Dual Human + Robot, PBR, Neural Voice)

![Reactor Core 3D — Live Bolu Engine 3D PBR Capture on Apple M3](docs/assets/reactor_core_3d_preview.png)

*Live native framebuffer capture from **Bolu Engine (AXIM-OS Exclusive)** running on Apple M3 (zero CUDA): articulated white/chrome **Unit-07 Robot** and playable **Human Commander Elena** (press `C` to swap live, neural `en-US-AriaNeural` voice callouts), pulsing golden fusion core with counter-rotating containment rings, cyan coolant tower, swirling sparks, `ReflectionProbe`, and live `AximAssetPipeline` verification of Aseprite & Houdini/glTF assets.*

See [examples/reactor_core_3d/README.md](examples/reactor_core_3d/README.md) to play or open in the Bolu 3D Editor.

---

## Live 2D Sample: *AXIM Sentinel: Memory Arena*

![AXIM Sentinel: Memory Arena — Live AXIM-OS Apple M3 GPU Render & Simulation](docs/assets/bolu_axim_showcase_preview.png)

*Live 300-tick simulation rendered offscreen via AXIM-OS native graphics (`Metal` on `Apple M3`, zero CUDA) showing player energy-core collection trails (cyan), adaptive Sentinel pursuit (crimson), LDtk arena obstacles, and persistent Rust SIMD NPC memory recalls (`final_score: 550`, `npc_memories_stored: 4`, `npc_memory_recalls: 6`).*

See [examples/bolu_axim_showcase/README.md](examples/bolu_axim_showcase/README.md) to run the playable scene or regenerate the simulation telemetry.

---

## Architecture Overview

```mermaid
flowchart TD
    Startup["Bolu Process Entry (Editor & Exported Games)"] --> Gate["Compiled Rust Security Gate (libbolu_axim_gate.a)"]
    Gate -->|CUDA Bypass / Missing AXIM-OS / Unlicensed| Exit["Hard Exit (Process Terminated)"]
    Gate -->|Verified AXIM-OS + Valid Seal/Keygen| Core["Bolu C++ Engine Core (2D & 3D Renderer + Scene Tree)"]
    Core --> Mod["modules/axim_os/ C++ Bridge"]
    Mod --> Gfx["AXIM Graphics (Vulkan SPIR-V / Metal Zero-Copy Shared Buffers)"]
    Mod --> Gpu["AXIM Compute & Inference (axim_gpu_vulkan / axim_metal)"]
    Mod --> Mem["Persistent Rust SIMD NPC Memory (AximNPCMemory)"]
    Mod --> Pipe["AximAssetPipeline (Aseprite, GIMP, Houdini, DAWs, Tiled/LDtk)"]
```

---

## Creative & Production Pipeline

Bolu is designed to sit at the center of a professional studio stack:

| Domain | Supported External Tools & Formats | Bolu Integration |
| :--- | :--- | :--- |
| **2D Art & Pixel Animation** | **Aseprite** (`.ase`, `.aseprite`), **GIMP** (`.xcf`), PNG, WebP, SVG | Native binary header inspection (`AximAssetPipeline.inspect_aseprite`, `inspect_gimp_xcf`) + 2D renderer |
| **3D & Procedural Worlds** | **Houdini** (`.hda`, `.usd`, `.abc`, `.gltf`, `.glb`), Blender (glTF 2.0 / FBX) | Native 3D PBR pipeline + AXIM-OS Vulkan/Metal compute-to-render shared buffers |
| **Audio & Sound Design** | **DAWs** (WAV, OGG, FLAC, MIDI `.mid`) | Multi-bus real-time audio engine + asset validation via `AximAssetPipeline` |
| **Levels & World Design** | **Built-in 2D/3D Scene Editor**, **Tiled** (`.tmj`), **LDtk** (`.ldtk`) | Native JSON level manifest loader (`AximAssetPipeline.load_level_manifest`) |
| **AI / NPC Intelligence** | **AXIM-OS** + **AXIM Memory SDK** | Persistent, tenant-isolated Rust SIMD vector memory (`AximNPCMemory`) + zero-copy GPU inference (`AximRuntime`) |

---

## Quick Start

### 1. Install & Activate AXIM-OS (Required)

```bash
pip install axim-os
python3 -m axim auth activate <YOUR_LICENSE_KEY>
```

### 2. Build Bolu Engine from Source

```bash
# Clone Bolu
git clone https://github.com/cognitus-cognitive/Bolu.git
cd Bolu

# Install SCons
pip install scons

# Build the stripped Rust AXIM-OS gate + C++ Bolu Editor (macOS Apple Silicon)
cd modules/axim_os/rust_gate && MACOSX_DEPLOYMENT_TARGET=11.0 cargo build --release && cd ../../..
python3 -m SCons platform=macos target=editor vulkan=no metal=no accesskit=no angle=no debug_symbols=no -j$(sysctl -n hw.ncpu)

# Linux (Vulkan SPIR-V)
python3 -m SCons platform=linuxbsd target=editor -j$(nproc)
```

### 3. Package & Install Standalone Desktop App (No IDE Required)

Bolu ships with its own full 2D & 3D visual editor (3D viewport, Scene tree, FileSystem, Property Inspector, Script & Shader editors) so users can install and launch it anytime without Antigravity or a terminal:

```bash
# macOS: build Bolu.app, create dist/Bolu-0.1.0-macos-arm64.dmg, and install to /Applications/Bolu.app
./tools/package_macos_app.sh

# Launch directly from Applications or Spotlight, or open a project in the editor:
open -a /Applications/Bolu.app
```

For **Windows (`.exe` ZIP)**, **macOS (`.dmg`)**, and **Linux (`.tar.gz` + `.desktop`)** releases, push a version tag (e.g. `git tag v0.1.0 && git push origin v0.1.0`) or trigger `.github/workflows/bolu_release.yml` in GitHub Actions.

### 4. Run the Verification Suite

```bash
# Run Rust security gate & NPC memory unit tests
cd modules/axim_os/rust_gate && cargo test && cd ../../..

# Run live AXIM-OS mini-game simulation & regenerate preview
python3 examples/bolu_axim_showcase/scripts/simulation_harness.py
```

---

## No-Code Creation via MCP (Bring Your Own Model)

Don't know how to code or configure GPU rendering? Connect **any AI model you already use** (Claude, ChatGPT, Gemini, Cursor, Windsurf, Antigravity, or local **Ollama**) to Bolu's zero-dependency **MCP Server** (`tools/bolu_mcp/server.py`) and build, import assets into, and GPU-render games in plain English:

```bash
# Verify all 7 no-code MCP tools end-to-end
python3 tools/bolu_mcp/test_mcp_server.py

# Or run directly with any local/cloud OpenAI-compatible model (BYOM)
BYOM_BASE_URL=http://localhost:11434/v1 BYOM_MODEL=qwen2.5:7b \
  python3 tools/bolu_mcp/byom_agent.py "Create a 2D arena game called Neon Pulse and render a preview"
```

See the full [MCP & Bring Your Own Model Guide](docs/MCP_BYOM_GUIDE.md).

---

## Documentation

- [MCP & Bring Your Own Model Guide](docs/MCP_BYOM_GUIDE.md) — No-code game creation & rendering with Claude, Cursor, Ollama, OpenAI, or Gemini

- [System Architecture](docs/ARCHITECTURE.md) — C++ core, Rust FFI boundary, zero-copy Vulkan/Metal graphics, and `AximRuntime` / `AximNPCMemory` APIs
- [AXIM-OS Security & Exclusivity Gate](docs/AXIM_SECURITY_GATE.md) — Hard enforcement codes, anti-CUDA guard, Keygen.sh / `~/.axim/license.seal` validation
- [2D / 3D / Audio / Level Asset Pipeline](docs/ASSET_PIPELINE.md) — Aseprite, GIMP, Houdini, DAWs, Tiled, and LDtk workflows
- [Build & Export Guide](docs/BUILD_GUIDE.md) — Compiling the Bolu Editor and AXIM-gated export templates for macOS, Linux, and Windows
- [Mini-Game Showcase](examples/bolu_axim_showcase/README.md) — *AXIM Sentinel: Memory Arena* walkthrough

---

## License & Attribution

- **Bolu AXIM-OS Integration (`modules/axim_os/`, Rust Security Gate, Documentation, Showcase)**: Copyright (c) 2026 Cognitus Lab. All Rights Reserved.
- **Upstream Engine Core**: Built upon [Godot Engine](https://github.com/godotengine/godot) (MIT License — see [LICENSE.txt](LICENSE.txt) and [COPYRIGHT.txt](COPYRIGHT.txt)).
