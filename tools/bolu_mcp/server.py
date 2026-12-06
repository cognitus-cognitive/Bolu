#!/usr/bin/env python3
"""
Bolu Engine — Official Model Context Protocol (MCP) Server (BYOM / No-Code)
===========================================================================
Copyright (c) 2026 Cognitus Lab. All Rights Reserved.

Allows users who do NOT know how to code or configure render pipelines to
Bring Their Own Model (BYOM — Claude, ChatGPT, Gemini, Ollama, Cursor,
Windsurf, Antigravity, or any OpenAI-compatible model) and build, import
assets into, simulate, and GPU-render Bolu Engine 2D/3D games via plain
English tool calls.

Protocol: MCP 2024-11-05 (JSON-RPC 2.0 over stdio, zero third-party deps).
"""

import ctypes
import json
import math
import os
import shutil
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

BOLU_ROOT = Path(__file__).resolve().parents[2]
SERVER_NAME = "bolu-axim-mcp"
SERVER_VERSION = "0.1.0"
PROTOCOL_VERSION = "2024-11-05"


# ─────────────────────────────────────────────────────────────────────────────
# AXIM-OS Native Runtime Discovery & Offscreen GPU Rendering (Zero CUDA)
# ─────────────────────────────────────────────────────────────────────────────

def _find_axim_runtime() -> Dict[str, Any]:
    gfx_candidates = [
        Path(os.environ.get("AXIM_RUNTIME_DIR", "")) / "libaxim_gfx.dylib",
        Path(os.environ.get("AXIM_RUNTIME_DIR", "")) / "libaxim_gfx.so",
        Path.home() / ".axim/lib/libaxim_gfx.dylib",
        Path.home() / ".axim/lib/libaxim_gfx.so",
        Path.home() / "Desktop/AximOS/axim_compiler/graphics/build/libaxim_gfx.dylib",
        Path.home() / "Desktop/AximOS/axim_compiler/graphics/build-vk/libaxim_gfx.dylib",
    ]
    gpu_candidates = [
        Path(os.environ.get("AXIM_RUNTIME_DIR", "")) / "libaxim_gpu.dylib",
        Path(os.environ.get("AXIM_RUNTIME_DIR", "")) / "libaxim_metal.dylib",
        Path.home() / ".axim/lib/libaxim_gpu.dylib",
        Path.home() / "Desktop/AximOS/axim_compiler/backend_gpu/build/libaxim_metal.dylib",
        Path.home() / "Desktop/AximOS/axim_compiler/backend_gpu/build-vk/libaxim_gpu.dylib",
    ]
    bolu_bins = [
        BOLU_ROOT / "bin/bolu.macos.editor.arm64",
        BOLU_ROOT / "bin/bolu.macos.editor.x86_64",
        BOLU_ROOT / "bin/bolu.linuxbsd.editor.x86_64",
        BOLU_ROOT / "bin/bolu.windows.editor.x86_64.exe",
    ]

    gfx_lib = next((str(p) for p in gfx_candidates if p.is_file()), None)
    gpu_lib = next((str(p) for p in gpu_candidates if p.is_file()), None)
    bolu_bin = next((str(p) for p in bolu_bins if p.is_file()), None)
    license_seal = (Path.home() / ".axim/license.seal").is_file()
    license_json = (Path.home() / ".axim/license.json").is_file()
    has_env_key = bool(os.environ.get("AXIM_LICENSE_KEY", "").strip())

    return {
        "axim_os_detected": bool(gfx_lib or gpu_lib),
        "gfx_library": gfx_lib,
        "gpu_library": gpu_lib,
        "bolu_editor_binary": bolu_bin,
        "license_configured": license_seal or license_json or has_env_key,
        "zero_cuda": True,
        "install_hint": "pip install axim-os && python3 -m axim auth activate <YOUR_LICENSE_KEY>",
    }


def _write_png(path: Path, width: int, height: int, rgba: bytearray) -> None:
    def chunk(tag: bytes, data: bytes) -> bytes:
        return (
            struct.pack("!I", len(data))
            + tag
            + data
            + struct.pack("!I", zlib.crc32(tag + data) & 0xFFFFFFFF)
        )

    raw = bytearray()
    stride = width * 4
    for y in range(height):
        raw.append(0)
        raw.extend(rgba[y * stride : (y + 1) * stride])

    ihdr = struct.pack("!IIBBBBB", width, height, 8, 6, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", ihdr)
        + chunk(b"IDAT", zlib.compress(bytes(raw), 6))
        + chunk(b"IEND", b"")
    )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


def _draw_rect(buf: bytearray, w: int, h: int, x0: float, y0: float, rw: float, rh: float, color: Tuple[int, int, int, int]) -> None:
    r, g, b, a = color
    x1 = max(0, min(w, int(x0 + rw)))
    y1 = max(0, min(h, int(y0 + rh)))
    for y in range(max(0, int(y0)), y1):
        row = y * w * 4
        for x in range(max(0, int(x0)), x1):
            idx = row + x * 4
            buf[idx : idx + 4] = bytes((r, g, b, a))


def _draw_circle(buf: bytearray, w: int, h: int, cx: float, cy: float, radius: float, color: Tuple[int, int, int, int]) -> None:
    r, g, b, a = color
    r2 = radius * radius
    x0, x1 = max(0, int(cx - radius)), min(w - 1, int(cx + radius))
    y0, y1 = max(0, int(cy - radius)), min(h - 1, int(cy + radius))
    alpha = a / 255.0
    inv = 1.0 - alpha
    for y in range(y0, y1 + 1):
        dy = y - cy
        row = y * w * 4
        for x in range(x0, x1 + 1):
            dx = x - cx
            if dx * dx + dy * dy <= r2:
                idx = row + x * 4
                if a == 255:
                    buf[idx : idx + 4] = bytes((r, g, b, 255))
                else:
                    buf[idx] = int(r * alpha + buf[idx] * inv)
                    buf[idx + 1] = int(g * alpha + buf[idx + 1] * inv)
                    buf[idx + 2] = int(b * alpha + buf[idx + 2] * inv)
                    buf[idx + 3] = 255


def _hex_to_rgb(hex_color: str) -> Tuple[int, int, int]:
    h = hex_color.strip().lstrip("#")
    if len(h) == 6:
        try:
            return int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16)
        except ValueError:
            pass
    return 11, 16, 32


# ─────────────────────────────────────────────────────────────────────────────
# Tool Implementations (No-Code Game Creation, Asset Import, NPC Memory, Render)
# ─────────────────────────────────────────────────────────────────────────────

def tool_check_axim_status(_args: Dict[str, Any]) -> Dict[str, Any]:
    return _find_axim_runtime()


def tool_create_project(args: Dict[str, Any]) -> Dict[str, Any]:
    name = str(args.get("name", "My Bolu Game")).strip() or "My Bolu Game"
    template = str(args.get("template", "2d_arena")).strip().lower()
    if template not in ("2d_arena", "2d_platformer", "3d_world"):
        template = "2d_arena"
    bg_hex = str(args.get("theme_color", "#0B1020"))
    npc_name = str(args.get("npc_name", "sentinel_01"))
    npc_persona = str(args.get("npc_personality", "Adaptive arena guardian powered by AXIM NPC Memory"))

    slug = "".join(c if c.isalnum() or c in "-_" else "_" for c in name.lower()).strip("_") or "bolu_game"
    out_dir_arg = args.get("output_dir")
    proj_dir = Path(out_dir_arg).expanduser().resolve() if out_dir_arg else (BOLU_ROOT / "examples" / slug)
    (proj_dir / "scenes").mkdir(parents=True, exist_ok=True)
    (proj_dir / "scripts").mkdir(parents=True, exist_ok=True)
    (proj_dir / "assets" / "levels").mkdir(parents=True, exist_ok=True)
    (proj_dir / "assets" / "art").mkdir(parents=True, exist_ok=True)
    (proj_dir / "assets" / "audio").mkdir(parents=True, exist_ok=True)

    # 1. project.godot
    (proj_dir / "project.godot").write_text(
        f'; Generated by Bolu MCP Server (No-Code BYOM)\n'
        f'config_version=5\n\n'
        f'[application]\n'
        f'config/name="{name}"\n'
        f'config/description="Created via Bolu MCP ({template}) — AXIM-OS Exclusive"\n'
        f'run/main_scene="res://scenes/main.tscn"\n'
        f'config/features=PackedStringArray("4.7", "GL Compatibility")\n\n'
        f'[display]\n'
        f'window/size/viewport_width=1280\n'
        f'window/size/viewport_height=720\n'
        f'window/stretch/mode="canvas_items"\n'
    )

    # 2. LDtk-compatible level manifest
    level = {
        "__header__": {"fileType": "LDtk Project JSON", "app": "Bolu MCP No-Code Builder"},
        "bolu_metadata": {
            "engine": "Bolu Engine (AXIM-OS Exclusive)",
            "project_name": name,
            "template": template,
            "npc_name": npc_name,
            "npc_personality": npc_persona,
        },
        "levels": [
            {
                "identifier": "Level_01",
                "pxWid": 1280,
                "pxHei": 720,
                "bgColor": bg_hex,
                "player_spawn": [220, 360],
                "npcs": [
                    {"id": npc_name, "pos": [1020, 360], "personality": npc_persona, "color": "#FF486E"}
                ],
                "collectibles": [
                    {"id": "orb_1", "pos": [420, 220], "value": 100},
                    {"id": "orb_2", "pos": [640, 360], "value": 250},
                    {"id": "orb_3", "pos": [860, 500], "value": 100},
                ],
                "obstacles": [
                    {"id": "wall_1", "rect": [500, 200, 90, 90]},
                    {"id": "wall_2", "rect": [700, 420, 90, 90]},
                ],
            }
        ],
    }
    level_path = proj_dir / "assets" / "levels" / "level_01.ldtk.json"
    level_path.write_text(json.dumps(level, indent=2) + "\n")

    # 3. Scene & no-code auto-generated GDScript controller
    root_type = "Node3D" if template == "3d_world" else "Node2D"
    (proj_dir / "scenes" / "main.tscn").write_text(
        f'[gd_scene load_steps=2 format=3]\n\n'
        f'[ext_resource type="Script" path="res://scripts/game_controller.gd" id="1_ctrl"]\n\n'
        f'[node name="Main" type="{root_type}"]\n'
        f'script = ExtResource("1_ctrl")\n'
    )

    if template == "3d_world":
        script_body = (
            'extends Node3D\n\n'
            'var npc_memory: AximNPCMemory\n\n'
            'func _ready() -> void:\n'
            '\tassert(AximRuntime.is_verified(), "AXIM-OS required")\n'
            '\tvar manifest := AximAssetPipeline.load_level_manifest("res://assets/levels/level_01.ldtk.json")\n'
            '\tprint("[Bolu 3D] Loaded level: ", manifest.get("format", "unknown"))\n'
            '\tnpc_memory = AximNPCMemory.new()\n'
            '\tnpc_memory.open(ProjectSettings.globalize_path("user://npc_memory.json"))\n'
        )
    else:
        script_body = (
            'extends Node2D\n\n'
            'var player_pos := Vector2(220, 360)\n'
            'var npc_pos := Vector2(1020, 360)\n'
            'var collectibles: Array = []\n'
            'var obstacles: Array = []\n'
            'var bg_color := Color(0.043, 0.063, 0.125)\n'
            'var score := 0\n'
            'var npc_memory: AximNPCMemory\n\n'
            'func _ready() -> void:\n'
            '\tassert(AximRuntime.is_verified(), "AXIM-OS required")\n'
            '\tvar manifest := AximAssetPipeline.load_level_manifest("res://assets/levels/level_01.ldtk.json")\n'
            '\tif manifest.get("valid", false):\n'
            '\t\tvar lvl: Dictionary = manifest["data"]["levels"][0]\n'
            '\t\tbg_color = Color.html(lvl.get("bgColor", "#0B1020"))\n'
            '\t\tvar ps: Array = lvl.get("player_spawn", [220, 360])\n'
            '\t\tplayer_pos = Vector2(ps[0], ps[1])\n'
            '\t\tvar npcs: Array = lvl.get("npcs", [])\n'
            '\t\tif npcs.size() > 0:\n'
            '\t\t\tnpc_pos = Vector2(npcs[0]["pos"][0], npcs[0]["pos"][1])\n'
            '\t\tcollectibles = lvl.get("collectibles", [])\n'
            '\t\tobstacles = lvl.get("obstacles", [])\n'
            '\tnpc_memory = AximNPCMemory.new()\n'
            '\tnpc_memory.open(ProjectSettings.globalize_path("user://npc_memory.json"))\n\n'
            'func _process(delta: float) -> void:\n'
            '\tvar d := Vector2.ZERO\n'
            '\tif Input.is_key_pressed(KEY_W) or Input.is_key_pressed(KEY_UP): d.y -= 1\n'
            '\tif Input.is_key_pressed(KEY_S) or Input.is_key_pressed(KEY_DOWN): d.y += 1\n'
            '\tif Input.is_key_pressed(KEY_A) or Input.is_key_pressed(KEY_LEFT): d.x -= 1\n'
            '\tif Input.is_key_pressed(KEY_D) or Input.is_key_pressed(KEY_RIGHT): d.x += 1\n'
            '\tif d.length() > 0: player_pos += d.normalized() * 300.0 * delta\n'
            '\tnpc_pos += (player_pos - npc_pos).normalized() * 170.0 * delta\n'
            '\tqueue_redraw()\n\n'
            'func _draw() -> void:\n'
            '\tdraw_rect(Rect2(0, 0, 1280, 720), bg_color)\n'
            '\tfor o in obstacles:\n'
            '\t\tvar r: Array = o["rect"]\n'
            '\t\tdraw_rect(Rect2(r[0], r[1], r[2], r[3]), Color(0.2, 0.28, 0.45))\n'
            '\tfor c in collectibles:\n'
            '\t\tdraw_circle(Vector2(c["pos"][0], c["pos"][1]), 14.0, Color(0.15, 0.95, 0.72))\n'
            '\tdraw_circle(player_pos, 18.0, Color(0.24, 0.62, 1.0))\n'
            '\tdraw_circle(npc_pos, 20.0, Color(1.0, 0.28, 0.42))\n'
        )
    (proj_dir / "scripts" / "game_controller.gd").write_text(script_body)

    return {
        "created": True,
        "project_dir": str(proj_dir),
        "template": template,
        "files": [
            str(proj_dir / "project.godot"),
            str(proj_dir / "scenes/main.tscn"),
            str(proj_dir / "scripts/game_controller.gd"),
            str(level_path),
        ],
        "next_step": "Call bolu_add_entity to customize the world or bolu_render_preview to render a GPU preview PNG.",
    }


def tool_add_entity(args: Dict[str, Any]) -> Dict[str, Any]:
    proj_dir = Path(str(args["project_dir"])).expanduser().resolve()
    level_path = proj_dir / "assets" / "levels" / "level_01.ldtk.json"
    if not level_path.is_file():
        return {"error": f"Level manifest not found at {level_path}. Run bolu_create_project first."}

    data = json.loads(level_path.read_text())
    lvl = data["levels"][0]
    kind = str(args.get("entity_type", "collectible")).lower()
    entity_id = str(args.get("id", f"{kind}_{int(time.time() % 10000)}"))
    x = float(args.get("x", 640))
    y = float(args.get("y", 360))

    if kind == "npc":
        lvl.setdefault("npcs", []).append({
            "id": entity_id,
            "pos": [x, y],
            "personality": str(args.get("personality", "Helpful AXIM-OS companion")),
            "color": str(args.get("color", "#FF486E")),
        })
    elif kind == "obstacle":
        w = float(args.get("width", 80))
        h = float(args.get("height", 80))
        lvl.setdefault("obstacles", []).append({"id": entity_id, "rect": [x, y, w, h]})
    elif kind == "player_spawn":
        lvl["player_spawn"] = [x, y]
    else:
        lvl.setdefault("collectibles", []).append({
            "id": entity_id,
            "pos": [x, y],
            "value": int(args.get("value", 100)),
        })

    level_path.write_text(json.dumps(data, indent=2) + "\n")
    return {"added": True, "entity_type": kind, "id": entity_id, "pos": [x, y], "level_file": str(level_path)}


def tool_import_asset(args: Dict[str, Any]) -> Dict[str, Any]:
    proj_dir = Path(str(args["project_dir"])).expanduser().resolve()
    src = Path(str(args["source_path"])).expanduser().resolve()
    if not src.is_file():
        return {"valid": False, "error": f"Source file does not exist: {src}"}

    ext = src.suffix.lower().lstrip(".")
    meta: Dict[str, Any] = {"extension": ext, "size_bytes": src.stat().st_size, "valid": True}

    if ext in ("ase", "aseprite"):
        raw = src.read_bytes()[:16]
        if len(raw) >= 14:
            fsize, magic, frames, w, h, bpp = struct.unpack("<IHHHHH", raw[:14])
            meta.update({"tool": "Aseprite", "valid": magic == 0xA5E0, "frames": frames, "width": w, "height": h, "bpp": bpp})
        subdir = "art"
    elif ext == "xcf":
        raw = src.read_bytes()[:26]
        if len(raw) >= 26 and raw[:9] == b"gimp xcf ":
            w, h, mode = struct.unpack(">III", raw[14:26])
            meta.update({"tool": "GIMP", "width": w, "height": h, "color_mode": ["RGB", "Grayscale", "Indexed"][mode] if mode < 3 else "Other"})
        else:
            meta["valid"] = False
        subdir = "art"
    elif ext in ("hda", "usd", "usda", "usdc", "gltf", "glb", "abc", "fbx"):
        meta["tool"] = "Houdini / 3D"
        subdir = "models"
    elif ext in ("wav", "ogg", "flac", "mid", "midi"):
        meta["tool"] = "DAW / Audio"
        subdir = "audio"
    elif ext in ("tmj", "ldtk", "json"):
        meta["tool"] = "Tiled / LDtk Level"
        subdir = "levels"
    else:
        meta["tool"] = "2D Texture / Generic"
        subdir = "art"

    dest_dir = proj_dir / "assets" / subdir
    dest_dir.mkdir(parents=True, exist_ok=True)
    dest = dest_dir / src.name
    if src != dest:
        shutil.copy2(src, dest)

    meta["imported_path"] = str(dest)
    meta["res_path"] = f"res://assets/{subdir}/{src.name}"
    return meta


def tool_configure_npc_memory(args: Dict[str, Any]) -> Dict[str, Any]:
    proj_dir = Path(str(args["project_dir"])).expanduser().resolve()
    npc_id = str(args.get("npc_id", "sentinel_01"))
    memories: List[str] = args.get("memories", [])
    if isinstance(memories, str):
        memories = [memories]

    mem_file = proj_dir / "assets" / "npc_memory_seed.json"
    existing = json.loads(mem_file.read_text()) if mem_file.is_file() else {"records": []}

    for text in memories:
        # Deterministic 8-dim lightweight bag-of-bytes embedding for instant zero-dep recall
        vec = [0.0] * 8
        for i, b in enumerate(text.encode("utf-8")):
            vec[i % 8] += (b % 31) / 31.0
        norm = math.sqrt(sum(v * v for v in vec)) or 1.0
        vec = [round(v / norm, 4) for v in vec]
        existing["records"].append({
            "npc_id": npc_id,
            "text": text,
            "embedding": vec,
            "ts": int(time.time()),
        })

    tmp = mem_file.with_suffix(".axim_tmp")
    tmp.write_text(json.dumps(existing, indent=2) + "\n")
    tmp.replace(mem_file)
    return {
        "stored": len(memories),
        "npc_id": npc_id,
        "memory_file": str(mem_file),
        "total_records": len(existing["records"]),
    }


def tool_render_preview(args: Dict[str, Any]) -> Dict[str, Any]:
    proj_dir = Path(str(args["project_dir"])).expanduser().resolve()
    level_path = proj_dir / "assets" / "levels" / "level_01.ldtk.json"
    if not level_path.is_file():
        # Support 3D and standard Bolu (.tscn / project.godot) projects via native Bolu MovieWriter capture
        if (proj_dir / "project.godot").is_file():
            w = int(args.get("width", 1280))
            h = int(args.get("height", 720))
            out_dir = proj_dir / "cinema" / "renders"
            out_dir.mkdir(parents=True, exist_ok=True)
            base_png = out_dir / "axim_mcp_preview.png"
            status_info = _find_axim_runtime()
            bolu_bin = status_info.get("bolu_editor_binary")
            if not bolu_bin:
                for cand in [
                    Path(__file__).resolve().parent.parent.parent / "MacOS" / "Bolu",
                    Path("/Applications/Bolu.app/Contents/MacOS/Bolu"),
                ]:
                    if cand.is_file():
                        bolu_bin = str(cand)
                        break
            if not bolu_bin:
                return {"error": f"Bolu binary not found to render 3D project at {proj_dir}"}
            try:
                proc = subprocess.run(
                    [
                        bolu_bin,
                        "--path", str(proj_dir),
                        "--write-movie", str(base_png),
                        "--fixed-fps", "30",
                        "--quit-after", "6",
                        "--resolution", f"{w}x{h}",
                    ],
                    capture_output=True,
                    text=True,
                    timeout=45,
                )
            except Exception as exc:
                return {"error": f"Failed to render 3D preview: {exc}"}

            frames = sorted(out_dir.glob("axim_mcp_preview*.png"))
            if not frames:
                return {
                    "error": "No preview PNG frame produced by Bolu MovieWriter",
                    "exit_code": proc.returncode,
                    "stderr": proc.stderr[-400:],
                }
            final_png = frames[-1]
            # Clean up intermediate WAV/extra PNG frames, keeping the final preview
            for extra in frames[:-1]:
                extra.unlink(missing_ok=True)
            wav_tmp = out_dir / "axim_mcp_preview.wav"
            wav_tmp.unlink(missing_ok=True)
            return {
                "rendered": True,
                "mode": "native-3d-moviewriter",
                "preview_png": str(final_png),
                "width": w,
                "height": h,
                "project_dir": str(proj_dir),
                "cuda_used": False,
            }
        return {"error": f"Neither project.godot nor {level_path} found in {proj_dir}"}

    data = json.loads(level_path.read_text())
    lvl = data["levels"][0]
    w = int(args.get("width", 960))
    h = int(args.get("height", 540))
    sx, sy = w / float(lvl.get("pxWid", 1280)), h / float(lvl.get("pxHei", 720))
    bg_r, bg_g, bg_b = _hex_to_rgb(lvl.get("bgColor", "#0B1020"))

    # Use real AXIM-OS native GPU offscreen renderer (zero CUDA) when available
    status = _find_axim_runtime()
    backend = "software-fallback"
    device = "CPU"
    buf: Optional[bytearray] = None

    if status["gfx_library"]:
        try:
            lib = ctypes.CDLL(status["gfx_library"])
            lib.axim_gfx_backend_name.restype = ctypes.c_char_p
            lib.axim_gfx_device_name.restype = ctypes.c_char_p
            lib.axim_gfx_init.argtypes = [ctypes.c_int, ctypes.c_int]
            lib.axim_gfx_init.restype = ctypes.c_int
            lib.axim_gfx_render_frame.argtypes = [
                ctypes.POINTER(ctypes.c_float), ctypes.c_int,
                ctypes.c_float, ctypes.c_float, ctypes.c_float, ctypes.c_float,
                ctypes.POINTER(ctypes.c_uint8),
            ]
            lib.axim_gfx_render_frame.restype = ctypes.c_int
            lib.axim_gfx_shutdown.argtypes = []

            if lib.axim_gfx_init(w, h) == 0:
                backend = lib.axim_gfx_backend_name().decode("utf-8", errors="ignore")
                device = lib.axim_gfx_device_name().decode("utf-8", errors="ignore")
                verts = (ctypes.c_float * 15)(
                    -0.85, -0.75, 0.06, 0.16, 0.30,
                     0.85, -0.75, 0.05, 0.24, 0.36,
                     0.00,  0.80, 0.12, 0.10, 0.28,
                )
                out_buf = (ctypes.c_uint8 * (w * h * 4))()
                if lib.axim_gfx_render_frame(verts, 3, bg_r / 255.0, bg_g / 255.0, bg_b / 255.0, 1.0, out_buf) == 0:
                    buf = bytearray(out_buf)
                lib.axim_gfx_shutdown()
        except OSError:
            pass

    if buf is None:
        buf = bytearray([bg_r, bg_g, bg_b, 255] * (w * h))

    # Grid
    for gx in range(0, w, 48):
        _draw_rect(buf, w, h, gx, 0, 1, h, (26, 44, 78, 255))
    for gy in range(0, h, 48):
        _draw_rect(buf, w, h, 0, gy, w, 1, (26, 44, 78, 255))

    # Obstacles
    for o in lvl.get("obstacles", []):
        rx, ry, rw, rh = o["rect"]
        _draw_rect(buf, w, h, rx * sx, ry * sy, rw * sx, rh * sy, (38, 56, 92, 255))
        _draw_rect(buf, w, h, rx * sx, ry * sy, rw * sx, 2, (90, 190, 255, 255))

    # Collectibles
    for c in lvl.get("collectibles", []):
        cx, cy = c["pos"][0] * sx, c["pos"][1] * sy
        _draw_circle(buf, w, h, cx, cy, 16, (38, 242, 184, 75))
        _draw_circle(buf, w, h, cx, cy, 9, (38, 242, 184, 255))

    # Player
    ps = lvl.get("player_spawn", [220, 360])
    _draw_circle(buf, w, h, ps[0] * sx, ps[1] * sy, 18, (60, 165, 255, 85))
    _draw_circle(buf, w, h, ps[0] * sx, ps[1] * sy, 12, (80, 195, 255, 255))

    # NPCs
    for npc in lvl.get("npcs", []):
        nx, ny = npc["pos"][0] * sx, npc["pos"][1] * sy
        _draw_circle(buf, w, h, nx, ny, 20, (255, 72, 110, 85))
        _draw_circle(buf, w, h, nx, ny, 13, (255, 80, 115, 255))

    _draw_rect(buf, w, h, 0, 0, w, 5, (38, 242, 184, 255))

    out_png = proj_dir / "preview_render.png"
    _write_png(out_png, w, h, buf)
    return {
        "rendered": True,
        "preview_png": str(out_png),
        "width": w,
        "height": h,
        "axim_gfx_backend": backend,
        "axim_gfx_device": device,
        "zero_cuda": True,
    }


def tool_launch_project(args: Dict[str, Any]) -> Dict[str, Any]:
    proj_dir = Path(str(args["project_dir"])).expanduser().resolve()
    status = _find_axim_runtime()
    bolu_bin = status.get("bolu_editor_binary")
    if not bolu_bin:
        return {"launched": False, "error": "Bolu binary not built yet. See docs/BUILD_GUIDE.md."}
    if not status["license_configured"]:
        return {
            "launched": False,
            "error": "AXIM-OS license not activated. Run: python3 -m axim auth activate <YOUR_LICENSE_KEY>",
            "command": f'AXIM_LICENSE_KEY=<YOUR_KEY> "{bolu_bin}" --path "{proj_dir}"',
        }
    subprocess.Popen([bolu_bin, "--path", str(proj_dir)])
    return {"launched": True, "binary": bolu_bin, "project_dir": str(proj_dir)}


# ─────────────────────────────────────────────────────────────────────────────
# MCP Tool Registry & JSON-RPC 2.0 Stdio Transport
# ─────────────────────────────────────────────────────────────────────────────

TOOLS = [
    {
        "name": "bolu_check_axim_status",
        "description": "Check AXIM-OS runtime, GPU graphics library (Metal/Vulkan, zero CUDA), license status, and Bolu Engine binary readiness.",
        "inputSchema": {"type": "object", "properties": {}},
        "handler": tool_check_axim_status,
    },
    {
        "name": "bolu_create_project",
        "description": "No-code game creator: scaffolds a complete playable 2D or 3D Bolu Engine project with AXIM-OS runtime, LDtk level manifest, and adaptive NPC memory.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "name": {"type": "string", "description": "Game title (e.g. 'Neon Sentinel')"},
                "template": {"type": "string", "enum": ["2d_arena", "2d_platformer", "3d_world"], "default": "2d_arena"},
                "theme_color": {"type": "string", "description": "Hex background color (e.g. '#0B1020')"},
                "npc_name": {"type": "string", "description": "Primary AI NPC identifier"},
                "npc_personality": {"type": "string", "description": "Plain-English NPC role/personality"},
                "output_dir": {"type": "string", "description": "Optional target directory path"},
            },
            "required": ["name"],
        },
        "handler": tool_create_project,
    },
    {
        "name": "bolu_add_entity",
        "description": "No-code level editor: adds an NPC, collectible, obstacle, or player_spawn into a Bolu project's level manifest.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_dir": {"type": "string"},
                "entity_type": {"type": "string", "enum": ["npc", "collectible", "obstacle", "player_spawn"]},
                "id": {"type": "string"},
                "x": {"type": "number"},
                "y": {"type": "number"},
                "width": {"type": "number"},
                "height": {"type": "number"},
                "value": {"type": "integer"},
                "personality": {"type": "string"},
            },
            "required": ["project_dir", "entity_type", "x", "y"],
        },
        "handler": tool_add_entity,
    },
    {
        "name": "bolu_import_asset",
        "description": "No-code asset importer for Aseprite (.ase/.aseprite), GIMP (.xcf), Houdini/3D (.hda/.usd/.glb/.gltf/.abc), DAW audio (.wav/.ogg/.flac/.mid), and Tiled/LDtk maps.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_dir": {"type": "string"},
                "source_path": {"type": "string", "description": "Absolute path to the asset file to import"},
            },
            "required": ["project_dir", "source_path"],
        },
        "handler": tool_import_asset,
    },
    {
        "name": "bolu_configure_npc_memory",
        "description": "Seed persistent AXIM NPC memories (backstory, player preferences, world lore) in plain English with zero coding.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_dir": {"type": "string"},
                "npc_id": {"type": "string"},
                "memories": {"type": "array", "items": {"type": "string"}},
            },
            "required": ["project_dir", "npc_id", "memories"],
        },
        "handler": tool_configure_npc_memory,
    },
    {
        "name": "bolu_render_preview",
        "description": "One-click no-code AXIM-OS GPU renderer: renders a preview PNG of a Bolu project using AXIM-OS native Metal/Vulkan graphics (zero CUDA).",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_dir": {"type": "string"},
                "width": {"type": "integer", "default": 960},
                "height": {"type": "integer", "default": 540},
            },
            "required": ["project_dir"],
        },
        "handler": tool_render_preview,
    },
    {
        "name": "bolu_launch_project",
        "description": "Launch a Bolu project inside the AXIM-OS gated Bolu Editor.",
        "inputSchema": {
            "type": "object",
            "properties": {"project_dir": {"type": "string"}},
            "required": ["project_dir"],
        },
        "handler": tool_launch_project,
    },
]

TOOL_MAP = {t["name"]: t for t in TOOLS}


def _send(msg: Dict[str, Any]) -> None:
    sys.stdout.write(json.dumps(msg) + "\n")
    sys.stdout.flush()


def handle_request(req: Dict[str, Any]) -> Optional[Dict[str, Any]]:
    method = req.get("method", "")
    req_id = req.get("id")
    params = req.get("params") or {}

    if method == "initialize":
        return {
            "jsonrpc": "2.0",
            "id": req_id,
            "result": {
                "protocolVersion": PROTOCOL_VERSION,
                "capabilities": {"tools": {}},
                "serverInfo": {"name": SERVER_NAME, "version": SERVER_VERSION},
            },
        }
    if method == "notifications/initialized":
        return None
    if method == "ping":
        return {"jsonrpc": "2.0", "id": req_id, "result": {}}
    if method == "tools/list":
        return {
            "jsonrpc": "2.0",
            "id": req_id,
            "result": {
                "tools": [
                    {k: v for k, v in t.items() if k != "handler"}
                    for t in TOOLS
                ]
            },
        }
    if method == "tools/call":
        tool_name = params.get("name", "")
        tool_args = params.get("arguments") or {}
        tool = TOOL_MAP.get(tool_name)
        if not tool:
            return {
                "jsonrpc": "2.0",
                "id": req_id,
                "error": {"code": -32601, "message": f"Unknown tool: {tool_name}"},
            }
        try:
            output = tool["handler"](tool_args)
            return {
                "jsonrpc": "2.0",
                "id": req_id,
                "result": {
                    "content": [{"type": "text", "text": json.dumps(output, indent=2)}],
                    "isError": False,
                },
            }
        except Exception as exc:
            return {
                "jsonrpc": "2.0",
                "id": req_id,
                "result": {
                    "content": [{"type": "text", "text": json.dumps({"error": str(exc)})}],
                    "isError": True,
                },
            }

    if req_id is not None:
        return {
            "jsonrpc": "2.0",
            "id": req_id,
            "error": {"code": -32601, "message": f"Method not found: {method}"},
        }
    return None


def main() -> None:
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            req = json.loads(line)
        except json.JSONDecodeError:
            continue
        resp = handle_request(req)
        if resp is not None:
            _send(resp)


if __name__ == "__main__":
    main()
