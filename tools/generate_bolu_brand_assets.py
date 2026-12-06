#!/usr/bin/env python3
"""Generate Bolu Engine brand assets from docs/assets/bolu_logo_source.jpg."""

import os
import shutil
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

REPO_ROOT = Path(__file__).resolve().parent.parent
SOURCE_LOGO = REPO_ROOT / "docs" / "assets" / "bolu_logo_source.jpg"

BG_CREAM = (243, 239, 228)
GOLD = (189, 139, 80)
CHARCOAL = (58, 62, 63)


def extract_foreground_rgba(crop_rgb: Image.Image, target_color=None) -> Image.Image:
    """Convert cream-background crop to clean RGBA with smooth anti-aliased alpha."""
    w, h = crop_rgb.size
    out = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    src_px = crop_rgb.load()
    dst_px = out.load()

    br, bg_g, bb = BG_CREAM
    for y in range(h):
        for x in range(w):
            r, g, b = src_px[x, y]
            # Color distance from cream background
            dist = ((r - br) ** 2 + (g - bg_g) ** 2 + (b - bb) ** 2) ** 0.5
            # Smooth ramp: <= 14 is transparent bg, >= 75 is fully opaque
            if dist <= 14.0:
                alpha = 0
            elif dist >= 75.0:
                alpha = 255
            else:
                alpha = int(round((dist - 14.0) / (75.0 - 14.0) * 255.0))

            if alpha == 0:
                dst_px[x, y] = (0, 0, 0, 0)
            elif target_color is not None:
                dst_px[x, y] = (target_color[0], target_color[1], target_color[2], alpha)
            else:
                dst_px[x, y] = (r, g, b, alpha)
    return out


def make_bolu_icon(source: Image.Image, size: int = 1024) -> Image.Image:
    """Create a 1024x1024 macOS/Windows/Linux app icon using the authentic Bólú emblem."""
    # Crop just the gold geometric emblem with small padding
    emblem_crop = source.crop((102, 18, 356, 254))
    emblem_rgba = extract_foreground_rgba(emblem_crop, target_color=GOLD)

    img = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    pad = int(size * 0.08)
    radius = int(size * 0.22)

    # Warm cream squircle matching the official Bólú logo card
    mask = Image.new("L", (size, size), 0)
    ImageDraw.Draw(mask).rounded_rectangle([pad, pad, size - pad, size - pad], radius=radius, fill=255)
    bg_layer = Image.new("RGBA", (size, size), (*BG_CREAM, 255))
    img.paste(bg_layer, (0, 0), mask)

    # Subtle refined gold border around squircle
    border = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    ImageDraw.Draw(border).rounded_rectangle(
        [pad, pad, size - pad, size - pad],
        radius=radius,
        outline=(*GOLD, 110),
        width=max(3, size // 96),
    )
    img = Image.alpha_composite(img, border)

    # Scale emblem cleanly to fit centered in squircle (~62% of icon width)
    target_w = int(size * 0.62)
    aspect = emblem_rgba.height / float(emblem_rgba.width)
    target_h = int(round(target_w * aspect))
    emblem_scaled = emblem_rgba.resize((target_w, target_h), Image.Resampling.LANCZOS)

    ox = (size - target_w) // 2
    oy = (size - target_h) // 2
    img.alpha_composite(emblem_scaled, (ox, oy))
    return img


def load_font(size: int, bold: bool = False):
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


def make_splash(source: Image.Image) -> Image.Image:
    """Create an 800x600 boot splash screen featuring the authentic Bólú logo."""
    w, h = 800, 600
    img = Image.new("RGBA", (w, h), (*BG_CREAM, 255))

    # Resize the full Bólú logo cleanly and center it
    logo_h = 390
    logo_w = int(round(source.width * (logo_h / float(source.height))))
    logo_resized = source.resize((logo_w, logo_h), Image.Resampling.LANCZOS).convert("RGBA")
    img.alpha_composite(logo_resized, ((w - logo_w) // 2, 55))

    draw = ImageDraw.Draw(img)

    # Subtle gold accent bar below wordmark
    bar_w = 220
    bar_x = (w - bar_w) // 2
    draw.rounded_rectangle([bar_x, 468, bar_x + bar_w, 472], radius=2, fill=(*GOLD, 255))

    sub_font = load_font(17, bold=False)
    badge_font = load_font(13, bold=True)

    sub = "2D & 3D VISUAL CREATION STUDIO  •  AXIM-OS EXCLUSIVE"
    sb = draw.textbbox((0, 0), sub, font=sub_font)
    sw = sb[2] - sb[0]
    draw.text(((w - sw) // 2, 492), sub, fill=(*CHARCOAL, 235), font=sub_font)

    badge = "v0.1.0  |  ZERO CUDA  |  VULKAN • METAL • DX12"
    bb = draw.textbbox((0, 0), badge, font=badge_font)
    bw = bb[2] - bb[0]
    draw.text(((w - bw) // 2, 532), badge, fill=(130, 118, 100, 230), font=badge_font)

    return img


def main():
    if not SOURCE_LOGO.exists():
        raise FileNotFoundError(f"Missing source logo: {SOURCE_LOGO}")

    source = Image.open(SOURCE_LOGO).convert("RGB")
    print(f"Loaded source Bólú logo: {source.size}")

    icon_1024 = make_bolu_icon(source, 1024)

    # 1. main/app_icon.png (128x128)
    icon_1024.resize((128, 128), Image.Resampling.LANCZOS).save(REPO_ROOT / "main" / "app_icon.png")
    print("Saved main/app_icon.png")

    # 2. main/splash.png (800x600)
    make_splash(source).save(REPO_ROOT / "main" / "splash.png")
    print("Saved main/splash.png")

    # 3. platform/windows/godot.ico & godot_console.ico
    for ico_name in ("godot.ico", "godot_console.ico"):
        win_ico = REPO_ROOT / "platform" / "windows" / ico_name
        if win_ico.parent.exists():
            icon_1024.save(
                win_ico,
                format="ICO",
                sizes=[(16, 16), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)],
            )
            print(f"Saved {win_ico}")

    # 4. macOS Bolu.icns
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
            icon_1024.resize((dim, dim), Image.Resampling.LANCZOS).save(iconset_dir / fname)

        out_icns = REPO_ROOT / "misc" / "dist" / "macos_tools.app" / "Contents" / "Resources" / "Bolu.icns"
        subprocess.run(["iconutil", "-c", "icns", str(iconset_dir), "-o", str(out_icns)], check=True)
        shutil.rmtree(iconset_dir)
        print(f"Saved {out_icns}")

    # 5. docs/assets/bolu_icon.png (512x512)
    icon_1024.resize((512, 512), Image.Resampling.LANCZOS).save(REPO_ROOT / "docs" / "assets" / "bolu_icon.png")
    print("Saved docs/assets/bolu_icon.png")


if __name__ == "__main__":
    main()
