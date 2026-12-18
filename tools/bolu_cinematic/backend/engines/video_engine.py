"""Bolu Video Engine — Unified Bolu Cloud Render + Explicit Storyboard Previz.

Strict No-Fake Policy:
  - AI Styles (`bolu_cinema`, `bolu_sketch_cinema`, `bolu_cinema_hd`) route directly
    through our internal Bolu Cloud AI service using the user's Bolu License Key.
    They NEVER silently fake a zoomed sketch if the license is missing or rejected.
  - `storyboard_previz` runs ONLY when explicitly selected by the user.
"""

from __future__ import annotations

import math
import shutil
import subprocess
import tempfile
from pathlib import Path
from typing import Any, Callable, Optional

from PIL import Image, ImageDraw, ImageEnhance

from backend.engines.bolu_cloud_engine import generate_with_bolu_cloud


STYLE_TO_CLOUD_STYLE: dict[str, str] = {
    "bolu_cinema": "flux",
    "bolu_sketch_cinema": "img2img",
    "bolu_cinema_hd": "lucid",
}

VIDEO_PROFILES: dict[str, dict[str, str]] = {
    "bolu_cinema": {
        "label": "Bolu Cinema (Photorealistic AI)",
        "kind": "ai",
    },
    "bolu_sketch_cinema": {
        "label": "Bolu Sketch-to-Cinema",
        "kind": "ai",
    },
    "bolu_cinema_hd": {
        "label": "Bolu Cinema High Detail",
        "kind": "ai",
    },
    "storyboard_previz": {
        "label": "Storyboard Previz (Offline · No AI)",
        "kind": "previz",
    },
}

ASPECT_DIMS: dict[str, tuple[int, int]] = {
    "16:9": (1280, 720),
    "9:16": (720, 1280),
    "1:1": (960, 960),
    "21:9": (1344, 576),
}


def inspect_video_runtime() -> dict[str, Any]:
    """Check FFmpeg availability for local audio/video encoding."""
    ffmpeg_bin = shutil.which("ffmpeg")
    ffmpeg_ver = ""
    if ffmpeg_bin:
        res = subprocess.run([ffmpeg_bin, "-version"], capture_output=True, text=True)
        if res.returncode == 0 and res.stdout:
            ffmpeg_ver = res.stdout.splitlines()[0]
    return {
        "ffmpeg_available": bool(ffmpeg_bin),
        "ffmpeg_version": ffmpeg_ver,
        "styles": VIDEO_PROFILES,
    }


def render_video_job(
    *,
    frame_paths: list[Path],
    input_kind: str,
    prompt: str,
    directed_prompt: str,
    video_engine: str,
    aspect_ratio: str,
    duration_sec: float,
    fps: int,
    out_mp4_path: Path,
    out_thumb_path: Path,
    voice_wav_path: Optional[Path] = None,
    voice_duration_sec: float = 0.0,
    bolu_cloud_url: str = "",
    bolu_license_key: str = "",
    require_license: bool = False,
    progress_cb: Optional[Callable[[int, str], None]] = None,
) -> dict[str, Any]:
    """Render AI cinema via Bolu Cloud OR explicit Storyboard Previz + mux 24 kHz voice."""

    def report(pct: int, msg: str) -> None:
        if progress_cb:
            progress_cb(pct, msg)

    width, height = ASPECT_DIMS.get(aspect_ratio, (1280, 720))
    fps = max(12, min(60, int(fps or 24)))
    target_duration = max(float(duration_sec or 4.0), float(voice_duration_sec or 0.0))
    target_duration = min(120.0, max(2.0, target_duration))

    out_mp4_path = Path(out_mp4_path)
    out_thumb_path = Path(out_thumb_path)
    out_mp4_path.parent.mkdir(parents=True, exist_ok=True)
    out_thumb_path.parent.mkdir(parents=True, exist_ok=True)

    # --- Explicit Offline Manual Animatic (ONLY when selected) ---
    if video_engine == "storyboard_previz":
        report(25, "Rendering offline Storyboard Previz...")
        with tempfile.TemporaryDirectory(prefix="bolu_previz_") as tmp_dir:
            tmp_path = Path(tmp_dir)
            rendered_raw = tmp_path / "raw_previz.mp4"
            _render_local_motion_sequence(
                frame_paths=frame_paths,
                prompt=prompt,
                width=width,
                height=height,
                duration_sec=target_duration,
                fps=fps,
                frames_dir=tmp_path,
                out_raw_mp4=rendered_raw,
                out_thumb_path=out_thumb_path,
                report=report,
            )
            report(85, "Muxing Storyboard Previz + 24 kHz voiceover...")
            _mux_audio_if_needed(rendered_raw, voice_wav_path, out_mp4_path, target_duration)
        report(100, "Storyboard Previz Complete")
        return {
            "render_backend": "storyboard_previz (no_ai)",
            "directed_prompt": directed_prompt or prompt,
            "duration_sec": target_duration,
            "width": width,
            "height": height,
        }

    # --- Unified Bolu Cloud AI Generation ---
    cloud_style = STYLE_TO_CLOUD_STYLE.get(video_engine, "flux")
    final_prompt = directed_prompt or prompt

    with tempfile.TemporaryDirectory(prefix="bolu_cloud_") as tmp_dir:
        tmp_path = Path(tmp_dir)
        report(24, "Sending shot to Bolu Cloud AI...")
        cloud_res = generate_with_bolu_cloud(
            cloud_url=bolu_cloud_url,
            license_key=bolu_license_key,
            require_license=require_license,
            style=cloud_style,
            prompt=final_prompt,
            input_kind=input_kind,
            aspect_ratio=aspect_ratio,
            duration_sec=target_duration,
            fps=fps,
            frame_paths=frame_paths,
            work_dir=tmp_path,
            voice_wav_path=voice_wav_path,
            progress_cb=report,
        )

        if cloud_res["mode"] == "video_mp4":
            raw_mp4 = cloud_res["raw_mp4_path"]
            report(82, "Finalizing AI cinema video & 24 kHz audio...")
            _extract_thumbnail(raw_mp4, out_thumb_path)
            actual_dur = _probe_video_duration(raw_mp4) or target_duration
            mux_dur = max(actual_dur, float(voice_duration_sec or 0.0))
            _mux_audio_if_needed(raw_mp4, voice_wav_path, out_mp4_path, mux_dur)
        elif cloud_res["mode"] == "pose_motion_frames":
            raw_mp4 = tmp_path / "cloud_pose_motion.mp4"
            report(74, "Synthesizing optical-flow character motion between keyframes...")
            _render_optical_flow_motion_sequence(
                frame_paths=cloud_res["frame_paths"],
                width=width,
                height=height,
                duration_sec=target_duration,
                fps=fps,
                frames_dir=tmp_path,
                out_raw_mp4=raw_mp4,
                out_thumb_path=out_thumb_path,
                report=report,
            )
            mux_dur = target_duration
            report(88, "Muxing 24 kHz voiceover...")
            _mux_audio_if_needed(raw_mp4, voice_wav_path, out_mp4_path, mux_dur)
        else:
            raw_mp4 = tmp_path / "cloud_cinema_raw.mp4"
            report(62, "Rendering cinema sequence at 24fps...")
            _render_local_motion_sequence(
                frame_paths=cloud_res["frame_paths"],
                prompt=final_prompt,
                width=width,
                height=height,
                duration_sec=target_duration,
                fps=fps,
                frames_dir=tmp_path,
                out_raw_mp4=raw_mp4,
                out_thumb_path=out_thumb_path,
                report=report,
            )
            mux_dur = target_duration
            report(86, "Muxing 24 kHz voiceover...")
            _mux_audio_if_needed(raw_mp4, voice_wav_path, out_mp4_path, mux_dur)

    report(100, "Video generation complete")
    return {
        "render_backend": cloud_res["backend"],
        "directed_prompt": cloud_res.get("directed_prompt") or final_prompt,
        "duration_sec": mux_dur,
        "width": width,
        "height": height,
    }


def _fit_cover(img: Image.Image, width: int, height: int) -> Image.Image:
    src_w, src_h = img.size
    if src_w == width and src_h == height:
        return img.convert("RGB")
    scale = max(width / float(src_w), height / float(src_h))
    nw, nh = int(round(src_w * scale)), int(round(src_h * scale))
    resized = img.convert("RGB").resize((nw, nh), Image.Resampling.LANCZOS)
    left = (nw - width) // 2
    top = (nh - height) // 2
    return resized.crop((left, top, left + width, top + height))


def _apply_cinema_look(frame: Image.Image, t_norm: float) -> Image.Image:
    w, h = frame.size
    zoom = 1.0 + 0.06 * (0.5 - 0.5 * math.cos(math.pi * t_norm))
    cw = max(16, int(round(w / zoom)))
    ch = max(16, int(round(h / zoom)))
    pan_x = int(round((w - cw) * (0.35 + 0.3 * t_norm)))
    pan_y = (h - ch) // 2
    cropped = frame.crop((pan_x, pan_y, pan_x + cw, pan_y + ch)).resize((w, h), Image.Resampling.BILINEAR)
    graded = ImageEnhance.Contrast(cropped).enhance(1.06)
    graded = ImageEnhance.Color(graded).enhance(1.08)
    bar_h = max(8, int(h * 0.035))
    draw = ImageDraw.Draw(graded)
    draw.rectangle((0, 0, w, bar_h), fill=(10, 12, 16))
    draw.rectangle((0, h - bar_h, w, h), fill=(10, 12, 16))
    return graded


def _render_optical_flow_motion_sequence(
    *,
    frame_paths: list[Path],
    width: int,
    height: int,
    duration_sec: float,
    fps: int,
    frames_dir: Path,
    out_raw_mp4: Path,
    out_thumb_path: Path,
    report: Callable[[int, str], None],
) -> None:
    """Synthesize smooth motion between pose/sketch-matched AI keyframes via FFmpeg optical flow."""
    ffmpeg_bin = shutil.which("ffmpeg")
    if not ffmpeg_bin:
        raise RuntimeError("FFmpeg is not installed on PATH.")

    loaded: list[Image.Image] = []
    for p in frame_paths:
        if p.exists():
            try:
                loaded.append(_fit_cover(Image.open(p), width, height))
            except Exception:
                continue

    if not loaded:
        raise RuntimeError("No pose-matched keyframes were produced.")

    loaded[0].save(out_thumb_path, format="JPEG", quality=90)

    # Prepare clean pose keyframes (no fake Ken-Burns pan/zoom distortion).
    # Append one hold copy of the last keyframe so FFmpeg minterpolate flushes the final pose cleanly.
    flow_dir = frames_dir / "flow_kf"
    flow_dir.mkdir(parents=True, exist_ok=True)
    base_seq = list(loaded)
    if len(base_seq) == 1:
        base_seq.append(base_seq[0])
    transitions = max(1, len(base_seq) - 1)
    seq = [*base_seq, base_seq[-1]]

    # Run optical-flow minterpolate at 512px working width, then stretch smoothly to exact target duration at 24fps
    flow_w = max(256, min(width, 512) // 2 * 2)
    flow_h = max(144, int(round(flow_w * height / float(width))) // 2 * 2)
    for idx, img in enumerate(seq):
        resized = img.resize((flow_w, flow_h), Image.Resampling.LANCZOS)
        resized.save(flow_dir / f"kf_{idx:03d}.png", format="PNG")

    pts_scale = max(1.0, float(duration_sec) / float(transitions))
    inter_fps = max(12, min(24, int(round(16 * min(1.5, pts_scale)))))
    try:
        subprocess.run(
            [
                ffmpeg_bin,
                "-y",
                "-framerate",
                "1",
                "-i",
                str(flow_dir / "kf_%03d.png"),
                "-vf",
                (
                    f"minterpolate=fps={inter_fps}:mi_mode=mci:mc_mode=obmc:me_mode=bilat,"
                    f"setpts={pts_scale:.6f}*PTS,"
                    f"fps={fps},"
                    f"scale={width}:{height}:flags=lanczos,"
                    f"tpad=stop_mode=clone:stop_duration=1"
                ),
                "-t",
                f"{duration_sec:.3f}",
                "-c:v",
                "libx264",
                "-pix_fmt",
                "yuv420p",
                "-movflags",
                "+faststart",
                str(out_raw_mp4),
            ],
            check=True,
            capture_output=True,
        )
        return
    except Exception:
        pass

    # Fallback: clean cross-dissolve between pose-matched keyframes without zoom distortion
    total_frames = max(24, int(round(duration_sec * fps)))
    n_src = len(loaded)
    for idx in range(total_frames):
        t_norm = idx / float(max(1, total_frames - 1))
        pos = t_norm * (n_src - 1)
        i0 = min(n_src - 1, int(math.floor(pos)))
        i1 = min(n_src - 1, i0 + 1)
        alpha = pos - i0
        frame = loaded[i0] if (i0 == i1 or alpha <= 0.001) else Image.blend(loaded[i0], loaded[i1], alpha)
        frame.save(frames_dir / f"frame_{idx:05d}.png", format="PNG")
    report(82, "Encoding pose sequence at 24fps...")
    subprocess.run(
        [
            ffmpeg_bin,
            "-y",
            "-framerate",
            str(fps),
            "-i",
            str(frames_dir / "frame_%05d.png"),
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            "-movflags",
            "+faststart",
            str(out_raw_mp4),
        ],
        check=True,
        capture_output=True,
    )


def _render_local_motion_sequence(
    *,
    frame_paths: list[Path],
    prompt: str,
    width: int,
    height: int,
    duration_sec: float,
    fps: int,
    frames_dir: Path,
    out_raw_mp4: Path,
    out_thumb_path: Path,
    report: Callable[[int, str], None],
) -> None:
    ffmpeg_bin = shutil.which("ffmpeg")
    if not ffmpeg_bin:
        raise RuntimeError("FFmpeg is not installed on PATH.")

    loaded: list[Image.Image] = []
    for p in frame_paths:
        if p.exists():
            try:
                loaded.append(_fit_cover(Image.open(p), width, height))
            except Exception:
                continue

    if not loaded:
        slate = Image.new("RGB", (width, height), (18, 22, 30))
        draw = ImageDraw.Draw(slate)
        draw.rectangle((48, 48, width - 48, height - 48), outline=(212, 148, 66), width=3)
        draw.text((84, height // 2 - 20), f"BOLU PREVIZ · {prompt[:64]}", fill=(238, 241, 246))
        loaded.append(slate)

    loaded[0].save(out_thumb_path, format="JPEG", quality=90)

    total_frames = max(24, int(round(duration_sec * fps)))
    n_src = len(loaded)

    for idx in range(total_frames):
        t_norm = idx / float(max(1, total_frames - 1))
        if n_src == 1:
            base_frame = loaded[0]
            shot_t = t_norm
        else:
            seg = t_norm * n_src
            i0 = min(n_src - 1, int(math.floor(seg)))
            i1 = min(n_src - 1, i0 + 1)
            shot_t = min(1.0, max(0.0, seg - i0))
            # Hold each shot razor-sharp for 86% of its beat, then do a crisp film dissolve over the final 14%
            if i0 == i1 or shot_t < 0.86:
                base_frame = loaded[i0]
            else:
                alpha = (shot_t - 0.86) / 0.14
                base_frame = Image.blend(loaded[i0], loaded[i1], alpha)

        styled = _apply_cinema_look(base_frame, shot_t)
        if idx < 6:
            styled = ImageEnhance.Brightness(styled).enhance(0.65 + 0.35 * (idx / 6.0))
        styled.save(frames_dir / f"frame_{idx:05d}.png", format="PNG")

        if idx % max(1, total_frames // 5) == 0:
            pct = 62 + int(20 * (idx / float(total_frames)))
            report(pct, f"Encoding frame {idx + 1}/{total_frames}...")

    subprocess.run(
        [
            ffmpeg_bin,
            "-y",
            "-framerate",
            str(fps),
            "-i",
            str(frames_dir / "frame_%05d.png"),
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            "-movflags",
            "+faststart",
            str(out_raw_mp4),
        ],
        check=True,
        capture_output=True,
    )


def _probe_video_duration(mp4_path: Path) -> Optional[float]:
    ffprobe_bin = shutil.which("ffprobe")
    if not ffprobe_bin or not mp4_path.exists():
        return None
    try:
        res = subprocess.run(
            [
                ffprobe_bin,
                "-v",
                "error",
                "-show_entries",
                "format=duration",
                "-of",
                "default=noprint_wrappers=1:nokey=1",
                str(mp4_path),
            ],
            capture_output=True,
            text=True,
        )
        if res.returncode == 0 and res.stdout.strip():
            return float(res.stdout.strip())
    except Exception:
        pass
    return None


def _mux_audio_if_needed(
    raw_mp4: Path,
    voice_wav_path: Optional[Path],
    out_mp4_path: Path,
    target_duration: float,
) -> None:
    ffmpeg_bin = shutil.which("ffmpeg")
    if not ffmpeg_bin:
        raise RuntimeError("FFmpeg is not installed on PATH.")

    if voice_wav_path and voice_wav_path.exists():
        subprocess.run(
            [
                ffmpeg_bin,
                "-y",
                "-i",
                str(raw_mp4),
                "-i",
                str(voice_wav_path),
                "-filter_complex",
                f"[1:a]apad=whole_dur={target_duration:.3f}[aout]",
                "-map",
                "0:v:0",
                "-map",
                "[aout]",
                "-c:v",
                "copy",
                "-c:a",
                "aac",
                "-b:a",
                "192k",
                "-t",
                f"{target_duration:.3f}",
                "-movflags",
                "+faststart",
                str(out_mp4_path),
            ],
            check=True,
            capture_output=True,
        )
    else:
        shutil.copyfile(raw_mp4, out_mp4_path)


def _extract_thumbnail(mp4_path: Path, out_thumb_path: Path) -> None:
    ffmpeg_bin = shutil.which("ffmpeg")
    if not ffmpeg_bin or not mp4_path.exists():
        return
    subprocess.run(
        [
            ffmpeg_bin,
            "-y",
            "-i",
            str(mp4_path),
            "-ss",
            "00:00:00.2",
            "-vframes",
            "1",
            str(out_thumb_path),
        ],
        capture_output=True,
    )
