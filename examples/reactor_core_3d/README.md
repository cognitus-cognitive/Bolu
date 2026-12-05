# Reactor Core 3D — Bolu Engine 3D PBR Sample

A playable 3D third-person sci-fi reactor chamber sample built for **Bolu Engine (AXIM-OS Exclusive)** demonstrating C++ 3D PBR rendering, dual playable characters (Human + Robot), neural human voice lines, sci-fi SFX, animated particles, and native AXIM-OS integration.

![Reactor Core 3D — Live Bolu Engine 3D Showcase](../../docs/assets/reactor_core_3d_preview.png)

## Highlights
- **Dual Playable Characters (`C` to swap live)**:
  - **Unit-07 (Robot Armor)**: Layered white/chrome armor, cyan arc core, orange shoulder pauldrons, dual antennae, thruster backpack, and coiled plasma rifle.
  - **Commander Elena (Human)**: Articulated human sci-fi commander in a navy/amber exo-suit with comms headset, plasma sidearm, and neural human voice callouts (`en-US-AriaNeural`).
- **Autonomous Dual-Character Patrol & Combat AI**: Both characters patrol the foreground catwalk and reactor bridge, aiming and firing at orbiting security drones with seamless instant takeover whenever you press `WASD`.
- **3D PBR Reactor Chamber**:
  - Pulsing golden fusion core with counter-rotating containment rings, 4 massive angled clamp arms, and 40 swirling golden plasma sparks.
  - Towering cyan coolant column with 6-tier spiral catwalks and 26 rising cyan energy motes.
  - `ReflectionProbe`, ACES Filmic `WorldEnvironment`, bloom/glow, and warm atmospheric fog.
- **Native AXIM-OS & Pipeline Integration**:
  - `AximRuntime` (verified AXIM-OS Metal/Vulkan runtime, zero CUDA)
  - `AximNPCMemory` (persistent Rust SIMD vector memory logging drone hit tactics)
  - `AximAssetPipeline` (live inspection of `assets/art/axim_emblem.aseprite` & `assets/models/reactor_crystal.gltf`)

## Running the Sample
```bash
# Play Mode
AXIM_LICENSE_KEY="<YOUR_AXIM_LICENSE_KEY>" \
  ../../bin/bolu.macos.editor.arm64 --path .

# Open inside the Bolu 3D Editor
AXIM_LICENSE_KEY="<YOUR_AXIM_LICENSE_KEY>" \
  ../../bin/bolu.macos.editor.arm64 -e --path .
```

## Controls
| Key | Action |
| :--- | :--- |
| `W` `A` `S` `D` / Arrows | Move (takes over immediately from Auto-Patrol) |
| `Space` | Jump |
| `Left Click` | Fire plasma blaster |
| `C` | Swap live between **Unit-07 (Robot)** and **Commander Elena (Human)** |
| `P` | Toggle Auto-Patrol AI on/off |
| `V` | Replay Commander Elena's neural voice briefing |
| `Tab` | Toggle mouse-look 3D camera orbit |
