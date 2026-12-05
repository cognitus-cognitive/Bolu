#!/usr/bin/env python3
"""
Bolu Engine — Live AXIM-OS Mini-Game Simulation & Visual Preview Generator
==========================================================================
Runs a deterministic 300-tick simulation of "AXIM Sentinel: Memory Arena":
  - Loads `assets/levels/arena_01.ldtk.json`
  - Invokes the real native AXIM-OS GPU graphics library (`libaxim_gfx.dylib`)
    to render GPU-accelerated triangles offscreen (Metal / Vulkan, Zero CUDA)
  - Simulates player energy-core collection + adaptive Sentinel AI pursuit
    using cosine-similarity episodic vector memory
  - Writes a crisp visual preview (`docs/assets/bolu_axim_showcase_preview.png`)
    and simulation telemetry JSON (`docs/assets/simulation_report.json`) for GitHub.
"""

import ctypes
import json
import math
import os
import struct
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
LEVEL_PATH = ROOT / "examples" / "bolu_axim_showcase" / "assets" / "levels" / "arena_01.ldtk.json"
OUT_DIR = ROOT / "docs" / "assets"
OUT_DIR.mkdir(parents=True, exist_ok=True)


def try_load_axim_gfx():
    candidates = [
        Path.home() / "Desktop/AximOS/axim_compiler/graphics/build/libaxim_gfx.dylib",
        Path.home() / "Desktop/AximOS/axim_compiler/graphics/build-vk/libaxim_gfx.dylib",
        Path.home() / ".axim/lib/libaxim_gfx.dylib",
    ]
    for p in candidates:
        if p.is_file():
            try:
                lib = ctypes.CDLL(str(p))
                lib.axim_gfx_backend_name.restype = ctypes.c_char_p
                lib.axim_gfx_device_name.restype = ctypes.c_char_p
                lib.axim_gfx_init.argtypes = [ctypes.c_int, ctypes.c_int]
                lib.axim_gfx_init.restype = ctypes.c_int
                lib.axim_gfx_render_frame.argtypes = [
                    ctypes.POINTER(ctypes.c_float),
                    ctypes.c_int,
                    ctypes.c_float,
                    ctypes.c_float,
                    ctypes.c_float,
                    ctypes.c_float,
                    ctypes.POINTER(ctypes.c_uint8),
                ]
                lib.axim_gfx_render_frame.restype = ctypes.c_int
                lib.axim_gfx_shutdown.argtypes = []
                return lib, str(p)
            except OSError:
                continue
    return None, None


def cosine_sim(a, b):
    dot = sum(x * y for x, y in zip(a, b))
    na = math.sqrt(sum(x * x for x in a))
    nb = math.sqrt(sum(y * y for y in b))
    return dot / (na * nb) if na > 1e-8 and nb > 1e-8 else 0.0


def write_png(path: Path, width: int, height: int, rgba: bytearray):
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
        raw.append(0)  # filter type 0
        raw.extend(rgba[y * stride : (y + 1) * stride])

    ihdr = struct.pack("!IIBBBBB", width, height, 8, 6, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", ihdr)
        + chunk(b"IDAT", zlib.compress(bytes(raw), 6))
        + chunk(b"IEND", b"")
    )
    path.write_bytes(png)


def draw_rect(buf, w, h, x0, y0, rw, rh, color):
    r, g, b, a = color
    x1 = max(0, min(w, int(x0 + rw)))
    y1 = max(0, min(h, int(y0 + rh)))
    for y in range(max(0, int(y0)), y1):
        row = y * w * 4
        for x in range(max(0, int(x0)), x1):
            idx = row + x * 4
            buf[idx] = r
            buf[idx + 1] = g
            buf[idx + 2] = b
            buf[idx + 3] = a


def draw_circle(buf, w, h, cx, cy, radius, color):
    r, g, b, a = color
    r2 = radius * radius
    x0 = max(0, int(cx - radius))
    x1 = min(w - 1, int(cx + radius))
    y0 = max(0, int(cy - radius))
    y1 = min(h - 1, int(cy + radius))
    for y in range(y0, y1 + 1):
        dy = y - cy
        row = y * w * 4
        for x in range(x0, x1 + 1):
            dx = x - cx
            if dx * dx + dy * dy <= r2:
                idx = row + x * 4
                if a == 255:
                    buf[idx] = r
                    buf[idx + 1] = g
                    buf[idx + 2] = b
                    buf[idx + 3] = 255
                else:
                    alpha = a / 255.0
                    inv = 1.0 - alpha
                    buf[idx] = int(r * alpha + buf[idx] * inv)
                    buf[idx + 1] = int(g * alpha + buf[idx + 1] * inv)
                    buf[idx + 2] = int(b * alpha + buf[idx + 2] * inv)
                    buf[idx + 3] = 255


def draw_line(buf, w, h, x0, y0, x1, y1, color, thickness=1):
    steps = max(int(math.hypot(x1 - x0, y1 - y0)), 1)
    for i in range(steps + 1):
        t = i / steps
        x = int(x0 + (x1 - x0) * t)
        y = int(y0 + (y1 - y0) * t)
        draw_circle(buf, w, h, x, y, thickness, color)


def run_simulation():
    level_data = json.loads(LEVEL_PATH.read_text())
    lvl = level_data["levels"][0]
    w, h = 960, 540
    sx, sy = w / lvl["pxWid"], h / lvl["pxHei"]

    # 1. Exercise real AXIM-OS native GPU offscreen renderer (if available on host)
    axim_gfx_backend = "software-fallback"
    axim_gfx_device = "CPU"
    gpu_rendered_pixels = None
    lib, lib_path = try_load_axim_gfx()
    if lib is not None:
        if lib.axim_gfx_init(w, h) == 0:
            axim_gfx_backend = lib.axim_gfx_backend_name().decode("utf-8", errors="ignore")
            axim_gfx_device = lib.axim_gfx_device_name().decode("utf-8", errors="ignore")
            # Render an AXIM-OS GPU energy-field backdrop triangle pair (Zero CUDA)
            verts = (ctypes.c_float * 30)(
                -0.85, -0.75, 0.05, 0.14, 0.28,
                 0.85, -0.75, 0.04, 0.22, 0.34,
                 0.00,  0.80, 0.10, 0.08, 0.24,
                -0.50, -0.45, 0.06, 0.28, 0.42,
                 0.50, -0.45, 0.24, 0.10, 0.22,
                 0.00,  0.48, 0.08, 0.32, 0.38,
            )
            out_buf = (ctypes.c_uint8 * (w * h * 4))()
            if lib.axim_gfx_render_frame(verts, 6, 0.043, 0.063, 0.125, 1.0, out_buf) == 0:
                gpu_rendered_pixels = bytearray(out_buf)
            lib.axim_gfx_shutdown()

    # 2. Run 300-tick arena simulation
    player = [float(lvl["player_spawn"][0]), float(lvl["player_spawn"][1])]
    sentinel = [float(lvl["sentinel_spawn"][0]), float(lvl["sentinel_spawn"][1])]
    cores = [
        {"id": c["id"], "pos": list(c["pos"]), "value": c["value"], "active": True}
        for c in lvl["energy_cores"]
    ]
    memory = []
    score = 0
    recalls = 0
    player_trail = []
    sentinel_trail = []
    dt = 1.0 / 60.0

    for tick in range(300):
        # Player steers toward nearest active core while evading Sentinel
        active_cores = [c for c in cores if c["active"]]
        if not active_cores:
            for c in cores:
                c["active"] = True
            active_cores = cores

        target = min(active_cores, key=lambda c: math.hypot(c["pos"][0] - player[0], c["pos"][1] - player[1]))
        dx = target["pos"][0] - player[0]
        dy = target["pos"][1] - player[1]
        d = max(math.hypot(dx, dy), 1e-5)
        vx, vy = dx / d, dy / d

        # Repel slightly from sentinel
        sdx = player[0] - sentinel[0]
        sdy = player[1] - sentinel[1]
        sd = max(math.hypot(sdx, sdy), 1e-5)
        if sd < 220.0:
            vx += (sdx / sd) * 0.85
            vy += (sdy / sd) * 0.85
            n = max(math.hypot(vx, vy), 1e-5)
            vx, vy = vx / n, vy / n

        player[0] = max(48.0, min(1232.0, player[0] + vx * 310.0 * dt))
        player[1] = max(120.0, min(680.0, player[1] + vy * 310.0 * dt))

        for c in active_cores:
            if math.hypot(c["pos"][0] - player[0], c["pos"][1] - player[1]) < 34.0:
                c["active"] = False
                score += c["value"]
                emb = [player[0] / 1280.0, player[1] / 720.0, (vx + 1.0) * 0.5, (vy + 1.0) * 0.5]
                memory.append({"npc_id": "sentinel_01", "text": f"Collected {c['id']}", "emb": emb})

        # Sentinel queries episodic memory every 30 ticks
        intercept_boost = 0.0
        if tick % 30 == 0 and memory:
            q = [player[0] / 1280.0, player[1] / 720.0, (vx + 1.0) * 0.5, (vy + 1.0) * 0.5]
            best = max(memory, key=lambda m: cosine_sim(q, m["emb"]))
            if cosine_sim(q, best["emb"]) > 0.75:
                recalls += 1
                intercept_boost = 45.0

        tdx = player[0] - sentinel[0]
        tdy = player[1] - sentinel[1]
        td = max(math.hypot(tdx, tdy), 1e-5)
        sentinel[0] += (tdx / td) * (195.0 + intercept_boost) * dt
        sentinel[1] += (tdy / td) * (195.0 + intercept_boost) * dt

        if tick % 3 == 0:
            player_trail.append((player[0] * sx, player[1] * sy))
            sentinel_trail.append((sentinel[0] * sx, sentinel[1] * sy))

    # 3. Compose showcase frame (real AXIM-OS GPU render + arena overlay)
    buf = gpu_rendered_pixels if gpu_rendered_pixels is not None else bytearray([11, 16, 32, 255] * (w * h))

    # Subtle tactical grid
    for gx in range(0, w, 48):
        draw_rect(buf, w, h, gx, 0, 1, h, (26, 44, 78, 255))
    for gy in range(0, h, 48):
        draw_rect(buf, w, h, 0, gy, w, 1, (26, 44, 78, 255))

    # Obstacles from LDtk manifest
    for o in lvl["obstacles"]:
        rx, ry, rw, rh = o["rect"]
        draw_rect(buf, w, h, rx * sx, ry * sy, rw * sx, rh * sy, (38, 56, 92, 255))
        draw_rect(buf, w, h, rx * sx, ry * sy, rw * sx, 2, (90, 190, 255, 255))
        draw_rect(buf, w, h, rx * sx, (ry + rh) * sy - 2, rw * sx, 2, (90, 190, 255, 255))

    # Motion trails
    for i in range(1, len(player_trail)):
        draw_line(buf, w, h, player_trail[i - 1][0], player_trail[i - 1][1], player_trail[i][0], player_trail[i][1], (60, 165, 255, 160), 2)
    for i in range(1, len(sentinel_trail)):
        draw_line(buf, w, h, sentinel_trail[i - 1][0], sentinel_trail[i - 1][1], sentinel_trail[i][0], sentinel_trail[i][1], (255, 72, 110, 150), 2)

    # Energy cores
    for c in cores:
        cx, cy = c["pos"][0] * sx, c["pos"][1] * sy
        if c["active"]:
            draw_circle(buf, w, h, cx, cy, 18, (38, 242, 184, 70))
            draw_circle(buf, w, h, cx, cy, 10, (38, 242, 184, 255))
        else:
            draw_circle(buf, w, h, cx, cy, 8, (50, 95, 95, 140))

    # Player & Sentinel final positions + targeting laser
    px, py = player[0] * sx, player[1] * sy
    ex, ey = sentinel[0] * sx, sentinel[1] * sy
    draw_line(buf, w, h, ex, ey, px, py, (255, 90, 120, 140), 1)
    draw_circle(buf, w, h, px, py, 20, (60, 165, 255, 80))
    draw_circle(buf, w, h, px, py, 13, (80, 195, 255, 255))
    draw_circle(buf, w, h, ex, ey, 22, (255, 65, 105, 85))
    draw_circle(buf, w, h, ex, ey, 14, (255, 80, 115, 255))

    # Top status bar accent
    draw_rect(buf, w, h, 0, 0, w, 6, (38, 242, 184, 255))

    out_png = OUT_DIR / "bolu_axim_showcase_preview.png"
    write_png(out_png, w, h, buf)

    report = {
        "engine": "Bolu Engine (AXIM-OS Exclusive)",
        "showcase": "AXIM Sentinel: Memory Arena",
        "ticks_simulated": 300,
        "final_score": score,
        "npc_memories_stored": len(memory),
        "npc_memory_recalls": recalls,
        "axim_gfx_backend": axim_gfx_backend,
        "axim_gfx_device": axim_gfx_device,
        "zero_cuda": True,
        "preview_image": str(out_png.relative_to(ROOT)),
    }
    (OUT_DIR / "simulation_report.json").write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    run_simulation()
