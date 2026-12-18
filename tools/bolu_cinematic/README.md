# Bolu Cinematic Studio (Standalone Sandbox)

Standalone 3D Pose & Animation, Sketch-to-Video, and 24 kHz Voice studio designed for clean debugging before merging into **Bolu Engine's Cinematic section**.

## Key Features
- **Zero-Backend Local Architecture:** Runs 100% on the user's PC with an embedded **SQLite** database (`data/bolu_cinematic.db`) that automatically creates its SQL schema and seeds defaults on first launch.
  - Optional local **PostgreSQL** support: set `BOLU_DB_URL="postgresql://user:pass@localhost:5432/bolu_cinematic"` and the same canonical `backend/schema.sql` automatically translates and applies itself.
- **3D Character Pose & Keyframe Stage (`Three.js`):** Interactive 15-joint articulated rig (`Pelvis`, `Spine`, `Chest`, `Neck`, `Head`, `L/R Shoulder`, `Elbow`, `Wrist`, `Hip`, `Knee`, `Ankle`), drag gizmo controls, `Move/Rotate/Scale`, pose presets, keyframe timeline with smooth interpolation, and multi-frame animation capture straight into the video generator.
- **2D Sketch-to-Video Canvas:** Multi-frame storyboard sketching (Pen, Brush, Eraser, Shapes, Onion Skin, Image Import) that sends your sketch frames straight into video generation.
- **Default Multimodal Director & Voice Engine (`GRRNMAKE/Sunny`):** Integrates `axim_os` and `GRRNMAKE/Sunny` (`https://huggingface.co/GRRNMAKE/Sunny`) for shot direction and 24 kHz voice synthesis (with built-in local offline voice fallback + live microphone recording).
- **Video Generation Underneath (`HunyuanVideo-1.5`):** Supports `HunyuanVideo-1.5` FP8 (14–16 GB VRAM), GGUF/CPU Offload (12 GB VRAM), BF16, lightweight diffusion fallback, plus an instant 0-VRAM Local Motion Preview renderer that muxes your 24 kHz voiceover via FFmpeg into an H.264/AAC MP4.

## Quickstart
```bash
python3 run.py
# Open http://127.0.0.1:7865
```

## Future Merge Contract with Bolu Engine
All endpoints under `/api/*` (`projects`, `scenes`, `sketches`, `voices`, `jobs`, `settings`) and `backend/engines/` are decoupled from the UI so they can mount directly inside Bolu's Cinematic dock once validated.
