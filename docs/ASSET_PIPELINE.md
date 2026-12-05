# 2D / 3D / Audio / Level Asset Pipeline

Bolu Engine integrates cleanly with industry-standard external creation tools via `AximAssetPipeline` and Godot's native importers.

## 2D Art & Animation
- **Aseprite (`.ase`, `.aseprite`)**: Use `AximAssetPipeline.inspect_aseprite("res://art/hero.aseprite")` to validate binary magic (`0xA5E0`), sprite dimensions, frame count, and color depth before slicing or animating.
- **GIMP (`.xcf`)**: Use `AximAssetPipeline.inspect_gimp_xcf("res://art/tileset.xcf")` to inspect XCF version, canvas dimensions, and color mode (`RGB`, `Grayscale`, `Indexed`) alongside PNG/WebP texture exports.

## 3D & Procedural Worlds
- **Houdini**: Export procedural geometry and environments as **glTF 2.0 (`.glb`/`.gltf`)**, **USD (`.usd`/`.usda`/`.usdc`)**, or **Alembic (`.abc`)**, or reference `.hda` assets in `AximAssetPipeline.inspect_asset()`.
- **Zero-Copy AI/Physics Mesh Updates**: Allocate GPU-resident buffers via `AximRuntime.shared_alloc()`, dispatch SPIR-V/Metal compute shaders via `AximRuntime.compute_into()`, and render without host copies.

## Audio & DAWs
- Import mastered stems from **Ableton Live, Logic Pro, FL Studio, or Reaper** as **WAV**, **OGG**, or **FLAC**, and sequence cues via **MIDI (`.mid`)** with Bolu's real-time audio bus mixer.

## Levels & Map Editors
- **Built-in 2D/3D Scene Editor**: Author scenes natively inside Bolu.
- **LDtk & Tiled**: Export `.ldtk` or `.tmj` JSON maps and load them directly via `AximAssetPipeline.load_level_manifest()` (demonstrated in `examples/bolu_axim_showcase/assets/levels/arena_01.ldtk.json`).
