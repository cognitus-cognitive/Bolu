#!/usr/bin/env python3
"""Generate Bolu Engine brand assets: app_icon.png, splash.png, Bolu.icns, and Windows .ico."""

import math
import os
import shutil
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter, ImageFont

REPO_ROOT = Path(__file__).resolve().parent.parent


def lerp(a: float, b: float, t: float) -> float:
    return a + (b - a) * t


def lerp_color(c1, c2, t: float):
    return tuple(int(round(lerp(a, b, t))) for a, b in zip(c1, c2))


def draw_gradient_polygon(size: int, points, c1, c2, width: int = 0, fill_interior=None):
    img = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    if fill_interior is not None:
        d = ImageDraw.Draw(img)
        d.polygon(points, fill=fill_interior)
    if width > 0:
        mask = Image.new("L", (size, size), 0)
        dm = ImageDraw.Draw(mask)
        dm.polygon(points, outline=255, width=width)
        grad = Image.new("RGBA", (size, size), (0, 0, 0, 0))
        px = grad.load()
        for y in range(size):
            for x in range(size):
                t = (x + y) / (2.0 * size)
                r, g, b = lerp_color(c1, c2, t)
                px[x, y] = (r, g, b, 255)
        img.paste(grad, (0, 0), mask)
    return img


def make_bolu_icon(size: int = 1024) -> Image.Image:
    # Supersample 2x for crisp edges
    ss = size
    img = Image.new("RGBA", (ss, ss), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    # macOS-style rounded squircle background
    pad = int(ss * 0.08)
    radius = int(ss * 0.22)
    bg = Image.new("RGBA", (ss, ss), (0, 0, 0, 0))
    bg_px = bg.load()
    c_top = (11, 16, 32)
    c_bot = (18, 28, 52)
    for y in range(ss):
        t = y / float(ss)
        r, g, b = lerp_color(c_top, c_bot, t)
        for x in range(ss):
            bg_px[x, y] = (r, g, b, 255)

    mask = Image.new("L", (ss, ss), 0)
    md = ImageDraw.Draw(mask)
    md.rounded_rectangle([pad, pad, ss - pad, ss - pad], radius=radius, fill=255)
    img.paste(bg, (0, 0), mask)

    # Subtle outer border on squircle
    border = Image.new("RGBA", (ss, ss), (0, 0, 0, 0))
    bd = ImageDraw.Draw(border)
    bd.rounded_rectangle(
        [pad, pad, ss - pad, ss - pad],
        radius=radius,
        outline=(38, 242, 184, 90),
        width=max(2, ss // 128),
    )
    img = Image.alpha_composite(img, border)

    # Soft cyan radial glow behind hexagon
    glow = Image.new("RGBA", (ss, ss), (0, 0, 0, 0))
    gd = ImageDraw.Draw(glow)
    cx, cy = ss // 2, ss // 2
    r_glow = int(ss * 0.30)
    gd.ellipse([cx - r_glow, cy - r_glow, cx + r_glow, cy + r_glow], fill=(38, 242, 184, 70))
    glow = glow.filter(ImageFilter.GaussianBlur(radius=ss * 0.09))
    img = Image.alpha_composite(img, glow)

    # Outer Hexagon
    hex_r = ss * 0.34
    hex_pts = []
    for i in range(6):
        ang = math.radians(60 * i - 90)
        hex_pts.append((cx + hex_r * math.cos(ang), cy + hex_r * math.sin(ang)))

    hex_layer = draw_gradient_polygon(
        ss,
        hex_pts,
        (38, 242, 184),
        (60, 165, 255),
        width=max(4, int(ss * 0.042)),
        fill_interior=(11, 16, 32, 235),
    )
    img = Image.alpha_composite(img, hex_layer)

    # Geometric Bold "B" glyph inside hexagon
    b_mask = Image.new("L", (ss, ss), 0)
    bdraw = ImageDraw.Draw(b_mask)
    left = int(ss * 0.36)
    top = int(ss * 0.31)
    bottom = int(ss * 0.69)
    mid_y = ss // 2
    stem_w = int(ss * 0.085)
    # Vertical stem
    bdraw.rectangle([left, top, left + stem_w, bottom], fill=255)
    # Upper bowl
    bdraw.rounded_rectangle(
        [left, top, int(ss * 0.63), mid_y + int(ss * 0.03)],
        radius=int(ss * 0.09),
        fill=255,
    )
    # Lower bowl
    bdraw.rounded_rectangle(
        [left, mid_y - int(ss * 0.03), int(ss * 0.65), bottom],
        radius=int(ss * 0.10),
        fill=255,
    )
    # Cutouts for bowls
    cut_l = left + stem_w
    bdraw.rounded_rectangle(
        [cut_l, top + int(ss * 0.055), int(ss * 0.56), mid_y - int(ss * 0.025)],
        radius=int(ss * 0.045),
        fill=0,
    )
    bdraw.rounded_rectangle(
        [cut_l, mid_y + int(ss * 0.028), int(ss * 0.575), bottom - int(ss * 0.055)],
        radius=int(ss * 0.05),
        fill=0,
    )

    grad = Image.new("RGBA", (ss, ss), (0, 0, 0, 0))
    gpx = grad.load()
    for y in range(ss):
        for x in range(ss):
            t = (x + y) / (2.0 * ss)
            r, g, b = lerp_color((38, 242, 184), (60, 165, 255), t)
            gpx[x, y] = (r, g, b, 255)
    b_layer = Image.new("RGBA", (ss, ss), (0, 0, 0, 0))
    b_layer.paste(grad, (0, 0), b_mask)
    img = Image.alpha_composite(img, b_layer)
    return img


def load_font(size: int, bold: bool = True):
    candidates = [
        "/System/Library/Fonts/SFNS.ttf",
        "/System/Library/Fonts/HelveticaNeue.ttc",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf" if bold else "/System/Library/Fonts/Supplemental/Arial.ttf",
    ]
    for path in candidates:
        if os.path.exists(path):
            try:
                return ImageFont.truetype(path, size=size)
            except Exception:
                continue
    return ImageFont.load_default()


def make_splash(icon_img: Image.Image) -> Image.Image:
    w, h = 800, 600
    img = Image.new("RGBA", (w, h), (11, 16, 32, 255))
    px = img.load()
    for y in range(h):
        t = y / float(h)
        r, g, b = lerp_color((10, 14, 28), (16, 24, 44), t)
        for x in range(w):
            px[x, y] = (r, g, b, 255)

    # Subtle grid lines
    grid = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    gd = ImageDraw.Draw(grid)
    for gx in range(0, w, 40):
        gd.line([(gx, 0), (gx, h)], fill=(38, 242, 184, 14), width=1)
    for gy in range(0, h, 40):
        gd.line([(0, gy), (w, gy)], fill=(60, 165, 255, 14), width=1)
    img = Image.alpha_composite(img, grid)

    # Place resized Bolu icon centered upper-middle
    icon_small = icon_img.resize((220, 220), Image.Resampling.LANCZOS)
    img.alpha_composite(icon_small, ((w - 220) // 2, 110))

    draw = ImageDraw.Draw(img)
    title_font = load_font(54, bold=True)
    sub_font = load_font(19, bold=False)
    badge_font = load_font(15, bold=True)

    title = "BOLU ENGINE"
    tb = draw.textbbox((0, 0), title, font=title_font)
    tw = tb[2] - tb[0]
    draw.text(((w - tw) // 2, 355), title, fill=(245, 250, 255, 255), font=title_font)

    # Accent bar
    bar_w = 240
    bar_x = (w - bar_w) // 2
    draw.rounded_rectangle([bar_x, 428, bar_x + bar_w, 433], radius=3, fill=(38, 242, 184, 255))

    sub = "2D & 3D VISUAL CREATION STUDIO  •  AXIM-OS EXCLUSIVE"
    sb = draw.textbbox((0, 0), sub, font=sub_font)
    sw = sb[2] - sb[0]
    draw.text(((w - sw) // 2, 452), sub, fill=(160, 210, 230, 255), font=sub_font)

    badge = "v0.1.0  |  ZERO CUDA  |  VULKAN • METAL • DX12"
    bb = draw.textbbox((0, 0), badge, font=badge_font)
    bw = bb[2] - bb[0]
    draw.text(((w - bw) // 2, 520), badge, fill=(110, 150, 175, 230), font=badge_font)

    return img


def main():
    print("Generating Bolu 1024x1024 master icon...")
    icon_1024 = make_bolu_icon(1024)

    # 1. main/app_icon.png (128x128)
    app_icon = icon_1024.resize((128, 128), Image.Resampling.LANCZOS)
    app_icon.save(REPO_ROOT / "main" / "app_icon.png")
    print("Saved main/app_icon.png")

    # 2. main/splash.png (800x600)
    splash = make_splash(icon_1024)
    splash.save(REPO_ROOT / "main" / "splash.png")
    print("Saved main/splash.png")

    # 3. platform/windows/godot.ico (multi-size)
    win_ico = REPO_ROOT / "platform" / "windows" / "godot.ico"
    if win_ico.parent.exists():
        icon_1024.save(
            win_ico,
            format="ICO",
            sizes=[(16, 16), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)],
        )
        print(f"Saved {win_ico}")

    # 4. macOS Bolu.icns using iconutil
    if sys.platform == "darwin" and shutil.which("iconutil"):
        iconset_dir = REPO_ROOT / "misc" / "dist" / "Bolu.iconset"
        if iconset_dir.exists():
            shutil.rmtree(iconset_dir)
        iconset_dir.mkdir(parents=True)

        icns_sizes = [
            ("icon_16x16.png", 16),
            ("icon_16x16@2x.png", 32),
            ("icon_32x32.png", 32),
            ("icon_32x32@2x.png", 64),
            ("icon_128x128.png", 128),
            ("icon_128x128@2x.png", 256),
            ("icon_256x256.png", 256),
            ("icon_256x256@2x.png", 512),
            ("icon_512x512.png", 512),
            ("icon_512x512@2x.png", 1024),
        ]
        for fname, dim in icns_sizes:
            resized = icon_1024.resize((dim, dim), Image.Resampling.LANCZOS)
            resized.save(iconset_dir / fname)

        out_icns = REPO_ROOT / "misc" / "dist" / "macos_tools.app" / "Contents" / "Resources" / "Bolu.icns"
        subprocess.run(["iconutil", "-c", "icns", str(iconset_dir), "-o", str(out_icns)], check=True)
        shutil.rmtree(iconset_dir)
        print(f"Saved {out_icns}")

    # 5. Also save master PNG in docs/assets for README & Linux desktop icon
    docs_icon = REPO_ROOT / "docs" / "assets" / "bolu_icon.png"
    docs_icon.parent.mkdir(parents=True, exist_ok=True)
    icon_1024.resize((512, 512), Image.Resampling.LANCZOS).save(docs_icon)
    print(f"Saved {docs_icon}")


if __name__ == "__main__":
    main()
