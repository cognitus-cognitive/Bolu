"""Bolu Cloud AI Client (Connects Studio -> Our Internal Bolu Cloud Worker).

Runs open during testing (`require_license=False`); attaches `X-Bolu-License`
when enabled for production billing.
"""

from __future__ import annotations

import base64
import io
import json
import re
import shutil
import subprocess
import tempfile
import time
import urllib.error
import urllib.request
import wave
from pathlib import Path
from typing import Any, Callable, Optional

from PIL import Image


VOICE_PROFILE_TO_SPEAKER: dict[str, str] = {
    "sunny_warm": "luna",
    "sunny_narrator": "orion",
    "sunny_studio": "thalia",
    "sunny_deep": "zeus",
    "sunny_british": "pandora",
    "sunny_ng_female": "helena",
    "sunny_ng_male": "apollo",
}


def _split_speech_chunks(text: str, max_chars: int = 480) -> list[str]:
    """Split long dialogue/narration cleanly on sentence boundaries (up to 10,000 chars)."""
    import re

    clean = re.sub(r"\s+", " ", (text or "").strip())[:10000]
    if not clean:
        return []
    if len(clean) <= max_chars:
        return [clean]

    sentences = re.split(r"(?<=[.!?])\s+", clean)
    chunks: list[str] = []
    cur = ""
    for sent in sentences:
        sent = sent.strip()
        if not sent:
            continue
        if len(sent) > max_chars:
            # Break very long sentence on clauses or spaces
            parts = re.split(r"(?<=[,;:])\s+", sent)
            for part in parts:
                part = part.strip()
                if not part:
                    continue
                if len(cur) + len(part) + 1 <= max_chars:
                    cur = f"{cur} {part}".strip()
                else:
                    if cur:
                        chunks.append(cur)
                    while len(part) > max_chars:
                        cut = part.rfind(" ", 0, max_chars)
                        cut = cut if cut > 40 else max_chars
                        chunks.append(part[:cut].strip())
                        part = part[cut:].strip()
                    cur = part
        elif len(cur) + len(sent) + 1 <= max_chars:
            cur = f"{cur} {sent}".strip()
        else:
            if cur:
                chunks.append(cur)
            cur = sent
    if cur:
        chunks.append(cur)
    return chunks


def _file_to_data_uri(image_path: Path) -> str:
    raw = image_path.read_bytes()
    ext = image_path.suffix.lower().lstrip(".") or "png"
    if ext == "jpg":
        ext = "jpeg"
    return f"data:image/{ext};base64,{base64.b64encode(raw).decode('ascii')}"


def _cloud_headers(license_key: str = "") -> dict[str, str]:
    headers = {
        "Content-Type": "application/json",
        "Accept": "application/json",
        "User-Agent": "BoluCinematicStudio/1.0",
    }
    key = (license_key or "").strip()
    if key:
        headers["X-Bolu-License"] = key
    return headers


def verify_bolu_license(cloud_url: str, license_key: str) -> dict[str, Any]:
    """Verify a customer's Bolu License Key against our Bolu Cloud Worker."""
    base = (cloud_url or "").strip().rstrip("/")
    req = urllib.request.Request(
        f"{base}/v1/license/verify",
        data=b"{}",
        headers=_cloud_headers(license_key),
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=15) as resp:
            return json.loads(resp.read().decode("utf-8"))
    except urllib.error.HTTPError as exc:
        raw = exc.read().decode("utf-8", errors="ignore")
        try:
            err_json = json.loads(raw)
            return {"valid": False, "status": exc.code, "error": err_json.get("error") or raw[:300]}
        except Exception:
            return {"valid": False, "status": exc.code, "error": raw[:300]}
    except Exception as exc:
        return {"valid": False, "error": f"Could not reach Bolu Cloud service: {exc}"}


def choreograph_with_bolu_cloud(
    *,
    cloud_url: str,
    license_key: str = "",
    prompt: str,
    character: str = "",
    duration_sec: float = 4.0,
) -> Optional[dict[str, Any]]:
    """Ask Sunny AI to convert a text motion description into 3D stage keyframes."""
    base = (cloud_url or "").strip().rstrip("/")
    if not base or not (prompt or "").strip():
        return None
    payload = json.dumps(
        {
            "prompt": prompt,
            "character": character,
            "duration_sec": float(duration_sec or 4.0),
        }
    ).encode("utf-8")
    req = urllib.request.Request(
        f"{base}/v1/sunny/choreograph",
        data=payload,
        headers=_cloud_headers(license_key),
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=45) as resp:
            data = json.loads(resp.read().decode("utf-8"))
            plan = data.get("plan")
            if isinstance(plan, dict) and (
                (isinstance(plan.get("actors"), list) and plan["actors"])
                or (isinstance(plan.get("keyframes"), list) and plan["keyframes"])
            ):
                return plan
            return None
    except Exception:
        return None


def direct_with_bolu_cloud(
    *,
    cloud_url: str,
    license_key: str = "",
    prompt: str,
    input_kind: str,
    frame_count: int = 1,
) -> Optional[str]:
    """Call Bolu Cloud for Sunny shot direction."""
    base = (cloud_url or "").strip().rstrip("/")
    if not base:
        return None
    payload = json.dumps(
        {"prompt": prompt, "input_kind": input_kind, "frame_count": frame_count}
    ).encode("utf-8")
    req = urllib.request.Request(
        f"{base}/v1/sunny/direct",
        data=payload,
        headers=_cloud_headers(license_key),
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=25) as resp:
            data = json.loads(resp.read().decode("utf-8"))
            return (data.get("directed_prompt") or "").strip() or None
    except Exception:
        return None


def _synth_single_cloud_chunk(
    *,
    base: str,
    license_key: str,
    ffmpeg_bin: str,
    text: str,
    speaker: str,
    out_wav_path: Path,
) -> bool:
    req = urllib.request.Request(
        f"{base}/v1/sunny/voice",
        data=json.dumps({"text": text, "speaker": speaker}).encode("utf-8"),
        headers=_cloud_headers(license_key),
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=60) as resp:
            raw = resp.read()
    except urllib.error.HTTPError as exc:
        if exc.code in (401, 402, 403):
            msg = exc.read().decode("utf-8", errors="ignore")
            raise RuntimeError(f"Bolu Cloud authorization issue ({exc.code}): {msg[:300]}") from exc
        return False
    except Exception:
        return False

    if len(raw) < 128:
        return False

    with tempfile.NamedTemporaryFile(suffix=".audio", delete=False) as tmp:
        tmp_in = Path(tmp.name)
        tmp_in.write_bytes(raw)
    try:
        subprocess.run(
            [
                ffmpeg_bin,
                "-y",
                "-i",
                str(tmp_in),
                "-ar",
                "24000",
                "-ac",
                "1",
                "-c:a",
                "pcm_s16le",
                str(out_wav_path),
            ],
            check=True,
            capture_output=True,
        )
    finally:
        if tmp_in.exists():
            tmp_in.unlink()
    return out_wav_path.exists() and out_wav_path.stat().st_size > 44


def voice_with_bolu_cloud(
    *,
    cloud_url: str,
    license_key: str = "",
    text: str,
    voice_profile: str = "sunny_warm",
    out_wav_path: Path,
) -> Optional[dict[str, Any]]:
    """Synthesize short or long speech via Bolu Cloud -> 24 kHz mono WAV."""
    base = (cloud_url or "").strip().rstrip("/")
    if not base:
        return None
    ffmpeg_bin = shutil.which("ffmpeg")
    if not ffmpeg_bin:
        return None

    speaker = VOICE_PROFILE_TO_SPEAKER.get(voice_profile, "luna")
    chunks = _split_speech_chunks(text, max_chars=480)
    if not chunks:
        return None

    out_wav_path = Path(out_wav_path)
    out_wav_path.parent.mkdir(parents=True, exist_ok=True)

    if len(chunks) == 1:
        ok = _synth_single_cloud_chunk(
            base=base,
            license_key=license_key,
            ffmpeg_bin=ffmpeg_bin,
            text=chunks[0],
            speaker=speaker,
            out_wav_path=out_wav_path,
        )
        if not ok:
            return None
    else:
        with tempfile.TemporaryDirectory(prefix="bolu_voice_chunks_") as tmp_dir:
            td = Path(tmp_dir)
            wav_parts: list[Path] = []
            for idx, chunk_text in enumerate(chunks):
                part_wav = td / f"part_{idx:03d}.wav"
                ok = _synth_single_cloud_chunk(
                    base=base,
                    license_key=license_key,
                    ffmpeg_bin=ffmpeg_bin,
                    text=chunk_text,
                    speaker=speaker,
                    out_wav_path=part_wav,
                )
                if not ok:
                    return None
                wav_parts.append(part_wav)

            concat_txt = td / "concat.txt"
            concat_txt.write_text(
                "\n".join(f"file '{p.as_posix()}'" for p in wav_parts),
                encoding="utf-8",
            )
            subprocess.run(
                [
                    ffmpeg_bin,
                    "-y",
                    "-f",
                    "concat",
                    "-safe",
                    "0",
                    "-i",
                    str(concat_txt),
                    "-ar",
                    "24000",
                    "-ac",
                    "1",
                    "-c:a",
                    "pcm_s16le",
                    str(out_wav_path),
                ],
                check=True,
                capture_output=True,
            )

    with wave.open(str(out_wav_path), "rb") as w:
        dur = round(w.getnframes() / float(w.getframerate() or 24000), 3)

    return {"backend": "bolu_cloud_voice_24khz", "sample_rate": 24000, "duration_sec": dur, "chunks": len(chunks)}


def check_bolu_cloud_capabilities(cloud_url: str) -> dict[str, bool]:
    """Query worker /health to see if GPU upstream or AI Gateway video is active."""
    base = (cloud_url or "").strip().rstrip("/")
    caps = {"gpu_upstream_active": False, "video_gateway_active": False}
    if not base:
        return caps
    req = urllib.request.Request(f"{base}/health", headers=_cloud_headers(), method="GET")
    try:
        with urllib.request.urlopen(req, timeout=8) as resp:
            data = json.loads(resp.read().decode("utf-8"))
            caps["gpu_upstream_active"] = bool(data.get("gpu_upstream_active"))
            caps["video_gateway_active"] = bool(data.get("video_gateway_active"))
    except Exception:
        pass
    return caps


def _encode_image_data_uri(image_path: Path, max_dim: int = 1024) -> str:
    img = Image.open(image_path).convert("RGB")
    img.thumbnail((max_dim, max_dim), Image.Resampling.LANCZOS)
    buf = io.BytesIO()
    img.save(buf, format="PNG")
    return f"data:image/png;base64,{base64.b64encode(buf.getvalue()).decode('ascii')}"


def render_frame_with_bolu_cloud(
    *,
    cloud_url: str,
    license_key: str = "",
    style: str = "img2img",
    prompt: str,
    aspect_ratio: str,
    ref_frame_path: Optional[Path] = None,
    anchor_frame_path: Optional[Path] = None,
    out_png_path: Path,
) -> Path:
    """Render one photorealistic frame (text-to-image or pose/sketch-conditioned img2img)."""
    base = (cloud_url or "").strip().rstrip("/")
    payload: dict[str, Any] = {
        "style": style,
        "prompt": prompt,
        "aspect_ratio": aspect_ratio,
        "frames_b64": [_encode_image_data_uri(ref_frame_path)] if (ref_frame_path and ref_frame_path.exists()) else [],
    }
    if anchor_frame_path and anchor_frame_path.exists():
        payload["anchor_b64"] = _encode_image_data_uri(anchor_frame_path)

    req = urllib.request.Request(
        f"{base}/v1/cinema/frame",
        data=json.dumps(payload).encode("utf-8"),
        headers=_cloud_headers(license_key),
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=120) as resp:
            raw = resp.read()
    except urllib.error.HTTPError as exc:
        msg = exc.read().decode("utf-8", errors="ignore")
        raise RuntimeError(f"Bolu Cloud AI frame error ({exc.code}): {msg[:400]}") from exc
    except Exception as exc:
        raise RuntimeError(f"Bolu Cloud Worker unreachable at {base} ({exc}).") from exc

    if len(raw) < 256:
        raise RuntimeError("Bolu Cloud AI returned an empty frame.")
    out_png_path.write_bytes(raw)
    return out_png_path


def _is_story_or_screenplay(prompt: str) -> bool:
    text = (prompt or "").strip()
    if not text:
        return False
    if re.search(r"\b(?:SCENE\s+\d+|INT\.|EXT\.)\b", text, re.IGNORECASE):
        return True
    sentences = [s.strip() for s in re.split(r"(?<=[.!?])\s+|\n+", text) if len(s.strip()) > 12]
    return len(text) >= 180 or len(sentences) >= 3


def _split_story_into_shots(prompt: str, target_shots: int = 6) -> list[str]:
    """Split a multi-scene screenplay or narrative prompt into distinct visual shot prompts."""
    raw = (prompt or "").strip()
    if not raw:
        return ["Photorealistic cinematic film shot"]

    lines = [ln.strip() for ln in raw.splitlines() if ln.strip()]
    scenes: list[tuple[str, list[str]]] = []
    cur_heading = ""
    cur_sents: list[str] = []

    heading_re = re.compile(r"^(?:SCENE\s*\d+\s*[:.-]?\s*)?(?:INT\.|EXT\.|SCENE\s*\d+)", re.IGNORECASE)
    for ln in lines:
        if heading_re.match(ln):
            if cur_sents or cur_heading:
                scenes.append((cur_heading, cur_sents))
            cur_heading = ln
            cur_sents = []
        else:
            parts = [s.strip() for s in re.split(r"(?<=[.!?])\s+", ln) if s.strip()]
            cur_sents.extend(parts)
    if cur_sents or cur_heading:
        scenes.append((cur_heading, cur_sents))

    # Extract opening setting/character anchor so dialogue-only shots never lose character or location identity
    opening_context = ""
    for ln in lines:
        if not heading_re.match(ln) and len(ln) > 25:
            opening_context = ln[:180].strip()
            break

    raw_beats: list[str] = []
    for s_idx, (heading, sents) in enumerate(scenes):
        if not sents and heading:
            raw_beats.append(heading)
            continue
        scene_prefix = heading or (opening_context if s_idx == 0 else "")
        step = 1 if len(sents) <= target_shots else 2
        for i in range(0, len(sents), step):
            chunk = " ".join(sents[i : i + step]).strip()
            if scene_prefix and scene_prefix[:40].lower() not in chunk.lower():
                raw_beats.append(f"{scene_prefix}. {chunk}")
            else:
                raw_beats.append(chunk)

    if not raw_beats:
        return [raw]

    if len(raw_beats) > target_shots:
        idxs = [round(i * (len(raw_beats) - 1) / (target_shots - 1)) for i in range(target_shots)]
        seen: set[int] = set()
        sampled = []
        for idx in idxs:
            if idx not in seen:
                seen.add(idx)
                sampled.append(raw_beats[idx])
        return sampled

    return raw_beats


SPEAKER_VOICE_ROTATION = [
    "sunny_ng_female",
    "sunny_warm",
    "sunny_ng_male",
    "sunny_narrator",
    "sunny_studio",
    "sunny_deep",
]


def parse_screenplay_turns(prompt: str, max_turns: int = 8) -> list[dict[str, Any]]:
    """Parse a screenplay or story prompt into ordered multi-turn beats with optional speaker dialogue.

    Supports both Fountain-style blocks:
        CLIENT
        (Laughing)
        Can AI braid hair?
    and inline colon dialogue:
        CLIENT: Can AI braid hair?
    """
    raw = (prompt or "").strip()
    if not raw:
        return [{"scene_heading": "", "visual_prompt": "Photorealistic cinematic shot", "speaker": "", "dialogue": "", "lip_sync": False}]

    lines = [ln.strip() for ln in raw.splitlines() if ln.strip()]
    heading_re = re.compile(r"^(?:SCENE\s*\d+\s*[:.-]?\s*)?(?:INT\.|EXT\.|SCENE\s*\d+)", re.IGNORECASE)
    speaker_only_re = re.compile(r"^([A-Z][A-Z0-9 _-]{1,24})$")
    inline_dialogue_re = re.compile(r"^([A-Z][A-Z0-9 _-]{1,24})(?:\s*\([^)]*\))?\s*:\s*(.+)$")

    opening_context = ""
    for ln in lines:
        if not heading_re.match(ln) and not speaker_only_re.match(ln) and len(ln) > 25:
            opening_context = ln[:180].strip()
            break

    turns: list[dict[str, Any]] = []
    cur_heading = ""
    i = 0
    while i < len(lines):
        ln = lines[i]
        if heading_re.match(ln):
            cur_heading = ln
            i += 1
            continue

        # 1. Inline dialogue: "CHIDINMA (Smiling): Sorry, Auntie..."
        m_inline = inline_dialogue_re.match(ln)
        if m_inline and not ln.upper().startswith(("SCENE", "MONTAGE", "TITLE", "CREDIT")):
            speaker = m_inline.group(1).strip()
            spoken = m_inline.group(2).strip()
            ctx = cur_heading or opening_context
            turns.append(
                {
                    "scene_heading": cur_heading,
                    "visual_prompt": f"{ctx}. Close-up live-action shot of {speaker.title()} speaking naturally with expressive facial emotion: {spoken}".strip(". "),
                    "speaker": speaker,
                    "dialogue": spoken,
                    "lip_sync": True,
                }
            )
            i += 1
            continue

        # 2. Fountain block dialogue: uppercase SPEAKER line followed by optional (parenthetical) and dialogue line(s)
        m_spk = speaker_only_re.match(ln)
        if m_spk and i + 1 < len(lines) and not ln.upper().startswith(("SCENE", "CUT TO", "FADE")):
            speaker = m_spk.group(1).strip()
            parenthetical = ""
            j = i + 1
            if j < len(lines) and lines[j].startswith("(") and lines[j].endswith(")"):
                parenthetical = lines[j].strip("()").strip()
                j += 1
            spoken_lines = []
            while j < len(lines) and not heading_re.match(lines[j]) and not speaker_only_re.match(lines[j]) and not inline_dialogue_re.match(lines[j]):
                spoken_lines.append(lines[j])
                j += 1
                if len(" ".join(spoken_lines)) > 160:
                    break
            if spoken_lines:
                spoken = " ".join(spoken_lines).strip()
                ctx = cur_heading or opening_context
                acting = f" ({parenthetical})" if parenthetical else ""
                turns.append(
                    {
                        "scene_heading": cur_heading,
                        "visual_prompt": f"{ctx}. Close-up live-action shot of {speaker.title()}{acting} speaking naturally: {spoken}".strip(". "),
                        "speaker": speaker,
                        "dialogue": spoken,
                        "lip_sync": True,
                    }
                )
                i = j
                continue

        # 3. Action / Montage beat
        ctx = cur_heading or (opening_context if not turns else "")
        clean_ln = ln.lstrip("•-* ").strip()
        if clean_ln and not clean_ln.lower().startswith("montage"):
            vis = f"{ctx}. {clean_ln}" if (ctx and ctx[:36].lower() not in clean_ln.lower()) else clean_ln
            turns.append(
                {
                    "scene_heading": cur_heading,
                    "visual_prompt": vis,
                    "speaker": "",
                    "dialogue": "",
                    "lip_sync": False,
                }
            )
        i += 1

    if not turns:
        return [{"scene_heading": "", "visual_prompt": raw, "speaker": "", "dialogue": "", "lip_sync": False}]

    if len(turns) > max_turns:
        # Prioritize speaking turns + evenly spaced action turns
        idxs = [round(k * (len(turns) - 1) / (max_turns - 1)) for k in range(max_turns)]
        seen: set[int] = set()
        turns = [turns[idx] for idx in idxs if not (idx in seen or seen.add(idx))]

    # Assign consistent Sunny voice profiles per unique speaker
    speaker_map: dict[str, str] = {}
    for t in turns:
        spk = t.get("speaker") or ""
        if spk:
            if spk not in speaker_map:
                speaker_map[spk] = SPEAKER_VOICE_ROTATION[len(speaker_map) % len(SPEAKER_VOICE_ROTATION)]
            t["voice_profile"] = speaker_map[spk]
        else:
            t["voice_profile"] = ""

    return turns


def generate_with_bolu_cloud(
    *,
    cloud_url: str,
    license_key: str = "",
    require_license: bool = False,
    style: str,
    prompt: str,
    input_kind: str,
    aspect_ratio: str,
    duration_sec: float,
    fps: int,
    frame_paths: list[Path],
    work_dir: Path,
    voice_wav_path: Optional[Path] = None,
    progress_cb: Optional[Callable[[int, str], None]] = None,
) -> dict[str, Any]:
    """Unified Bolu Cloud video generator (GPU/Gateway MP4, multi-scene story cinema, or pose-matched AI keyframes)."""
    base = (cloud_url or "").strip().rstrip("/")
    key = (license_key or "").strip()
    if require_license and not key:
        raise RuntimeError("Bolu License Key required. Or select 'Storyboard Previz (Offline)'.")

    valid_frames = [p for p in frame_paths if p.exists()]
    caps = check_bolu_cloud_capabilities(base)
    has_temporal_video = caps["gpu_upstream_active"] or caps["video_gateway_active"]

    # 1. Multi-scene screenplay / rich narrative mode -> render distinct photorealistic story shots
    # using pure FLUX/Lucid text-to-image (ZERO 3D studio grid or mannequin bleed).
    is_sketch_explicit = (style or "").lower() == "img2img" or input_kind == "sketch"
    if not has_temporal_video and _is_story_or_screenplay(prompt) and not is_sketch_explicit:
        target_shots = 8 if float(duration_sec or 4.0) >= 24.0 else 6 if float(duration_sec or 4.0) >= 8.0 else 4
        shot_beats = _split_story_into_shots(prompt, target_shots=target_shots)
        img_style = "lucid" if (style or "").lower() == "lucid" else "flux"

        if progress_cb:
            progress_cb(22, f"Sunny storyboarding {len(shot_beats)} cinematic shots from your script...")

        saved_frames: list[Path] = []
        directed_parts: list[str] = []
        for idx, beat in enumerate(shot_beats):
            if progress_cb:
                pct = 26 + int(48 * (idx / float(max(1, len(shot_beats)))))
                progress_cb(pct, f"Rendering live-action story shot {idx + 1}/{len(shot_beats)}...")
            shot_prompt = (
                f"Ultra-photorealistic 35mm live-action cinema film still, natural human expressions, "
                f"rich authentic location detail, cinematic lighting, shallow depth of field, zero CGI toys or studio grids. "
                f"Shot {idx + 1}: {beat}"
            )
            out_png = work_dir / f"bolu_story_shot_{idx:02d}.png"
            render_frame_with_bolu_cloud(
                cloud_url=base,
                license_key=key,
                style=img_style,
                prompt=shot_prompt,
                aspect_ratio=aspect_ratio,
                ref_frame_path=None,
                anchor_frame_path=None,
                out_png_path=out_png,
            )
            saved_frames.append(out_png)
            directed_parts.append(beat)

        return {
            "mode": "cinema_frames",
            "frame_paths": saved_frames,
            "directed_prompt": " | ".join(directed_parts[:3]),
            "backend": f"bolu_cloud_story_cinema ({img_style}, {len(saved_frames)} shots)",
        }

    # 2. Single-shot 3D pose or 2D sketch mode (when no temporal GPU video is online yet)
    if valid_frames and not has_temporal_video:
        sample_count = min(4, len(valid_frames)) if len(valid_frames) > 1 else 2
        if len(valid_frames) == 1:
            sampled_sources = [valid_frames[0], valid_frames[0]]
        else:
            indices = [
                round(i * (len(valid_frames) - 1) / (sample_count - 1))
                for i in range(sample_count)
            ]
            sampled_sources = [valid_frames[idx] for idx in indices]

        if progress_cb:
            progress_cb(28, "Sunny directing pose-matched cinema sequence...")
        directed = (
            direct_with_bolu_cloud(
                cloud_url=base,
                license_key=key,
                prompt=prompt,
                input_kind=input_kind,
                frame_count=len(sampled_sources),
            )
            or prompt
        )

        saved_frames = []
        anchor_path: Optional[Path] = None
        for idx, src_frame in enumerate(sampled_sources):
            if progress_cb:
                pct = 32 + int(38 * (idx / float(max(1, len(sampled_sources)))))
                progress_cb(pct, f"Rendering photorealistic AI keyframe {idx + 1}/{len(sampled_sources)}...")

            out_png = work_dir / f"bolu_pose_frame_{idx}.png"
            if idx == 0:
                cue = (
                    f"Ultra-photorealistic 35mm live-action film still. Use input image 0 ONLY for rough subject pose and layout; "
                    f"COMPLETELY REPLACE any dark 3D viewport background, floor grid, studio walls, or plastic mannequin/sketch shapes "
                    f"with a real-world environment, living subjects, and natural cinematic lighting. Zero 3D grid, zero mannequins. {directed}"
                )
                render_frame_with_bolu_cloud(
                    cloud_url=base,
                    license_key=key,
                    style="img2img",
                    prompt=cue,
                    aspect_ratio=aspect_ratio,
                    ref_frame_path=src_frame,
                    anchor_frame_path=None,
                    out_png_path=out_png,
                )
                anchor_path = out_png
            else:
                beat_note = (
                    "final dynamic follow-through with subtle camera push-in"
                    if idx == len(sampled_sources) - 1
                    else f"natural mid-action motion beat {idx + 1}"
                )
                cue = (
                    f"Seamless photorealistic live-action film continuation of input image 0 ({beat_note}). "
                    f"Keep the exact same real-world environment, lighting, and living subjects from input image 0 while advancing their motion. "
                    f"Never show any dark 3D grid, studio wall, or plastic mannequin. {directed}"
                )
                render_frame_with_bolu_cloud(
                    cloud_url=base,
                    license_key=key,
                    style="img2img",
                    prompt=cue,
                    aspect_ratio=aspect_ratio,
                    ref_frame_path=anchor_path,
                    anchor_frame_path=None,
                    out_png_path=out_png,
                )
            saved_frames.append(out_png)

        return {
            "mode": "pose_motion_frames",
            "frame_paths": saved_frames,
            "directed_prompt": directed,
            "backend": f"bolu_cloud_pose_motion ({style or 'flux-2-klein'})",
        }

    # Direct unified /v1/generate route (Open-Source GPU Speech-to-Video + Multi-Turn, AI Gateway Video, or pure prompt cinema)
    multi_turns: list[dict[str, Any]] = []
    if has_temporal_video and _is_story_or_screenplay(prompt):
        parsed_turns = parse_screenplay_turns(prompt, max_turns=8)
        per_action_dur = max(3.0, min(6.0, float(duration_sec or 8.0) / float(max(1, len(parsed_turns)))))
        for t_idx, turn in enumerate(parsed_turns):
            turn_entry: dict[str, Any] = {
                "turn_index": t_idx,
                "scene_heading": turn.get("scene_heading", ""),
                "prompt": turn["visual_prompt"],
                "speaker": turn.get("speaker", ""),
                "dialogue": turn.get("dialogue", ""),
                "lip_sync": bool(turn.get("lip_sync")),
                "duration_sec": per_action_dur,
                "audio_b64": "",
            }
            if turn.get("dialogue"):
                if progress_cb:
                    progress_cb(
                        18 + int(16 * (t_idx / float(max(1, len(parsed_turns))))),
                        f"Sunny synthesizing voice for {turn['speaker'].title()} (turn {t_idx + 1}/{len(parsed_turns)})...",
                    )
                turn_wav = work_dir / f"sunny_turn_{t_idx:02d}.wav"
                vo = voice_with_bolu_cloud(
                    cloud_url=base,
                    license_key=key,
                    text=turn["dialogue"],
                    voice_profile=turn.get("voice_profile") or "sunny_warm",
                    out_wav_path=turn_wav,
                )
                if vo and turn_wav.exists():
                    turn_entry["audio_b64"] = base64.b64encode(turn_wav.read_bytes()).decode("ascii")
                    turn_entry["duration_sec"] = max(2.5, float(vo.get("duration_sec") or per_action_dur))
            multi_turns.append(turn_entry)

    attached_audio_b64 = ""
    if voice_wav_path and voice_wav_path.exists():
        attached_audio_b64 = base64.b64encode(voice_wav_path.read_bytes()).decode("ascii")

    payload: dict[str, Any] = {
        "style": style or "flux",
        "prompt": prompt,
        "input_kind": input_kind,
        "aspect_ratio": aspect_ratio,
        "duration_sec": duration_sec,
        "fps": fps,
        "frames_b64": [_file_to_data_uri(p) for p in valid_frames[:8]],
        "audio_b64": attached_audio_b64,
        "multi_turn": bool(multi_turns),
        "turns": multi_turns,
    }
    if (style or "").lower() == "img2img" and valid_frames:
        img = Image.open(valid_frames[0]).convert("RGB").resize((512, 512), Image.Resampling.LANCZOS)
        buf = io.BytesIO()
        img.save(buf, format="PNG")
        payload["image_bytes"] = list(buf.getvalue())
        payload["strength"] = 0.72

    req = urllib.request.Request(
        f"{base}/v1/generate",
        data=json.dumps(payload).encode("utf-8"),
        headers=_cloud_headers(key),
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=600) as resp:
            ctype = (resp.headers.get("Content-Type") or "").lower()
            raw = resp.read()
    except urllib.error.HTTPError as exc:
        msg = exc.read().decode("utf-8", errors="ignore")
        raise RuntimeError(f"Bolu Cloud AI error ({exc.code}): {msg[:400]}") from exc
    except Exception as exc:
        raise RuntimeError(
            f"Bolu Cloud Worker is not live at {base} yet ({exc}). Deploy cloudflare_worker and set "
            "BOLU_CLOUD_URL=<your-worker-url>, or click 'Run Storyboard Previz (Offline)'."
        ) from exc

    if "application/json" in ctype or raw.lstrip().startswith(b"{"):
        data = json.loads(raw.decode("utf-8"))
        if data.get("mode") == "gpu_async_job" and data.get("gpu_job_id"):
            gpu_jid = str(data["gpu_job_id"])
            for _ in range(300):
                st_req = urllib.request.Request(
                    f"{base}/v1/gpu/jobs/{gpu_jid}",
                    headers=_cloud_headers(key),
                    method="GET",
                )
                with urllib.request.urlopen(st_req, timeout=20) as st_resp:
                    st_data = json.loads(st_resp.read().decode("utf-8"))
                if progress_cb and st_data.get("message"):
                    pct = 35 + int(45 * (float(st_data.get("progress") or 0) / 100.0))
                    progress_cb(min(82, pct), str(st_data["message"]))
                if st_data.get("status") == "completed":
                    dl_req = urllib.request.Request(
                        f"{base}/v1/gpu/jobs/{gpu_jid}/result.mp4",
                        headers=_cloud_headers(key),
                        method="GET",
                    )
                    with urllib.request.urlopen(dl_req, timeout=120) as dl_resp:
                        mp4_bytes = dl_resp.read()
                        be = dl_resp.headers.get("X-Bolu-Backend") or st_data.get("backend") or "bolu_cloud_gpu_s2v"
                    raw_mp4 = work_dir / "bolu_cloud_gpu.mp4"
                    raw_mp4.write_bytes(mp4_bytes)
                    return {
                        "mode": "video_mp4",
                        "raw_mp4_path": raw_mp4,
                        "directed_prompt": data.get("directed_prompt") or prompt,
                        "backend": be,
                    }
                if st_data.get("status") == "failed":
                    raise RuntimeError(f"Bolu Cloud GPU error: {st_data.get('error') or 'unknown failure'}")
                time.sleep(2.5)
            raise RuntimeError("Bolu Cloud GPU job timed out waiting for completion.")

        b64_list = data.get("frames_b64") or []
        if not b64_list:
            raise RuntimeError(f"Bolu Cloud AI returned unexpected response: {data}")
        saved_frames = []
        for idx, b64 in enumerate(b64_list):
            fp = work_dir / f"bolu_frame_{idx}.png"
            fp.write_bytes(base64.b64decode(str(b64).split(",")[-1]))
            saved_frames.append(fp)
        return {
            "mode": data.get("mode") or "cinema_frames",
            "frame_paths": saved_frames,
            "directed_prompt": data.get("directed_prompt") or prompt,
            "backend": data.get("backend") or f"bolu_cloud_ai ({style})",
        }

    if len(raw) < 512:
        raise RuntimeError("Bolu Cloud AI returned an empty video payload.")
    raw_mp4 = work_dir / "bolu_cloud_gpu.mp4"
    raw_mp4.write_bytes(raw)
    return {
        "mode": "video_mp4",
        "raw_mp4_path": raw_mp4,
        "directed_prompt": prompt,
        "backend": "bolu_cloud_gpu",
    }
