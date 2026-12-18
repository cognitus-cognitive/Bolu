"""Bolu Sunny Shot Director & Voice Engine.

Voice synthesis priority:
  1. Bolu Cloud AI (when customer Bolu License Key is active)
  2. Built-in Real Neural Human Voices (7 voices at 24 kHz WAV — works automatically)
  3. Offline fallback (`say` or tone cadence) ONLY if neural TTS is unreachable
"""

from __future__ import annotations

import asyncio
import math
import shutil
import struct
import subprocess
import tempfile
import wave
from pathlib import Path
from typing import Any

from backend.engines.bolu_cloud_engine import direct_with_bolu_cloud, voice_with_bolu_cloud


NEURAL_VOICE_MAP: dict[str, tuple[str, str]] = {
    "sunny_warm": ("en-US-AvaMultilingualNeural", "Ava Neural"),
    "sunny_narrator": ("en-US-AndrewMultilingualNeural", "Andrew Neural"),
    "sunny_studio": ("en-US-EmmaMultilingualNeural", "Emma Neural"),
    "sunny_deep": ("en-US-BrianMultilingualNeural", "Brian Neural"),
    "sunny_british": ("en-GB-SoniaNeural", "Sonia UK Neural"),
    "sunny_ng_female": ("en-NG-EzinneNeural", "Ezinne NG Neural"),
    "sunny_ng_male": ("en-NG-AbeoNeural", "Abeo NG Neural"),
}


def probe_axim_os() -> dict[str, Any]:
    """Inspect installed axim_os runtime."""
    info: dict[str, Any] = {"installed": False, "devices": []}
    try:
        import axim_os  # type: ignore

        info["installed"] = True
        try:
            devs = axim_os.devices()
            info["devices"] = [str(d) for d in devs] if devs else ["cpu"]
        except Exception:
            info["devices"] = ["cpu"]
    except Exception:
        pass
    return info


class SunnyDirectorEngine:
    """Unified Bolu director + 24 kHz voice engine."""

    def __init__(self, bolu_cloud_url: str = "", bolu_license_key: str = "") -> None:
        self.bolu_cloud_url = (bolu_cloud_url or "").strip().rstrip("/")
        self.bolu_license_key = (bolu_license_key or "").strip()

    def direct_shot(
        self,
        prompt: str,
        input_kind: str,
        frame_count: int = 1,
        has_voice: bool = False,
    ) -> dict[str, str]:
        """Enhance user prompt with crisp cinematic direction."""
        base = (prompt or "").strip() or "Cinematic character performance inside a lit studio stage"

        if self.bolu_cloud_url:
            cloud_dir = direct_with_bolu_cloud(
                cloud_url=self.bolu_cloud_url,
                license_key=self.bolu_license_key,
                prompt=base,
                input_kind=input_kind,
                frame_count=frame_count,
            )
            if cloud_dir:
                return {"directed_prompt": cloud_dir, "director_backend": "bolu_cloud_ai"}

        if input_kind == "stage_3d":
            stage_cue = (
                f"Photorealistic live-action film adaptation matching the {frame_count} 3D character pose frame(s), "
                "natural human motion, cinema lens depth-of-field, volumetric studio lighting"
            )
        elif input_kind == "sketch":
            stage_cue = (
                f"Photorealistic cinema adaptation following the composition and motion arrows of {frame_count} sketch frame(s), "
                "natural textures, atmospheric lighting, coherent temporal motion"
            )
        else:
            stage_cue = "Photorealistic 24fps cinematic framing, sharp detail, coherent motion"

        voice_cue = ", timed cleanly to spoken 24 kHz dialogue beats" if has_voice else ""
        directed = f"{base}. {stage_cue}{voice_cue}."
        return {"directed_prompt": directed, "director_backend": "sunny_director_prompt"}

    def synthesize_voice(
        self,
        text: str,
        out_wav_path: Path,
        voice_profile: str = "sunny_warm",
    ) -> dict[str, Any]:
        """Synthesize 24 kHz mono WAV speech."""
        clean_text = (text or "").strip()
        if not clean_text:
            raise ValueError("Voice script text cannot be empty.")

        out_wav_path = Path(out_wav_path)
        out_wav_path.parent.mkdir(parents=True, exist_ok=True)
        ffmpeg_bin = shutil.which("ffmpeg")

        if self.bolu_cloud_url:
            cloud_voice = voice_with_bolu_cloud(
                cloud_url=self.bolu_cloud_url,
                license_key=self.bolu_license_key,
                text=clean_text,
                voice_profile=voice_profile,
                out_wav_path=out_wav_path,
            )
            if cloud_voice is not None:
                return cloud_voice

        if ffmpeg_bin:
            voice_id, voice_label = NEURAL_VOICE_MAP.get(
                voice_profile, ("en-US-AvaMultilingualNeural", "Ava Neural")
            )
            try:
                import edge_tts  # type: ignore

                with tempfile.NamedTemporaryFile(suffix=".mp3", delete=False) as tmp:
                    tmp_mp3 = Path(tmp.name)
                try:
                    async def _synth() -> None:
                        comm = edge_tts.Communicate(clean_text, voice_id)
                        await comm.save(str(tmp_mp3))

                    asyncio.run(_synth())
                    if tmp_mp3.exists() and tmp_mp3.stat().st_size > 200:
                        _ffmpeg_to_24k_mono_wav(ffmpeg_bin, tmp_mp3, out_wav_path)
                        return {
                            "backend": f"neural_human_24khz ({voice_label})",
                            "sample_rate": 24000,
                            "duration_sec": _wav_duration(out_wav_path),
                        }
                finally:
                    if tmp_mp3.exists():
                        tmp_mp3.unlink()
            except Exception:
                pass

        say_bin = shutil.which("say")
        if say_bin and ffmpeg_bin:
            with tempfile.NamedTemporaryFile(suffix=".aiff", delete=False) as tmp:
                tmp_aiff = Path(tmp.name)
            try:
                subprocess.run([say_bin, "-o", str(tmp_aiff), clean_text], check=True, capture_output=True)
                _ffmpeg_to_24k_mono_wav(ffmpeg_bin, tmp_aiff, out_wav_path)
                return {
                    "backend": "offline_fallback_24khz (macOS say)",
                    "sample_rate": 24000,
                    "duration_sec": _wav_duration(out_wav_path),
                }
            finally:
                if tmp_aiff.exists():
                    tmp_aiff.unlink()

        duration = max(1.6, min(12.0, len(clean_text.split()) * 0.42))
        _write_cadence_wav(out_wav_path, clean_text, duration_sec=duration, sample_rate=24000)
        return {
            "backend": "offline_fallback_24khz (tone_cadence)",
            "sample_rate": 24000,
            "duration_sec": _wav_duration(out_wav_path),
        }


def _ffmpeg_to_24k_mono_wav(ffmpeg_bin: str, src_path: Path, dst_wav_path: Path) -> None:
    subprocess.run(
        [
            ffmpeg_bin,
            "-y",
            "-i",
            str(src_path),
            "-ar",
            "24000",
            "-ac",
            "1",
            "-c:a",
            "pcm_s16le",
            str(dst_wav_path),
        ],
        check=True,
        capture_output=True,
    )


def convert_audio_to_24k_wav(src_path: Path, dst_wav_path: Path) -> dict[str, Any]:
    """Normalize uploaded microphone audio to 24 kHz mono WAV."""
    ffmpeg_bin = shutil.which("ffmpeg")
    if not ffmpeg_bin:
        raise RuntimeError("FFmpeg is required to convert recorded audio.")
    dst_wav_path.parent.mkdir(parents=True, exist_ok=True)
    _ffmpeg_to_24k_mono_wav(ffmpeg_bin, src_path, dst_wav_path)
    return {
        "sample_rate": 24000,
        "duration_sec": _wav_duration(dst_wav_path),
    }


def _wav_duration(wav_path: Path) -> float:
    with wave.open(str(wav_path), "rb") as w:
        frames = w.getnframes()
        rate = w.getframerate() or 24000
        return round(frames / float(rate), 3)


def _write_cadence_wav(out_path: Path, text: str, duration_sec: float, sample_rate: int = 24000) -> None:
    total_samples = int(duration_sec * sample_rate)
    words = max(1, len(text.split()))
    with wave.open(str(out_path), "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(sample_rate)
        frames = bytearray()
        for i in range(total_samples):
            t = i / float(sample_rate)
            syllable = 0.5 + 0.5 * math.sin(2.0 * math.pi * (words / duration_sec) * t)
            carrier = 0.6 * math.sin(2.0 * math.pi * 175.0 * t) + 0.4 * math.sin(2.0 * math.pi * 350.0 * t)
            env = min(1.0, t / 0.05) * min(1.0, (duration_sec - t) / 0.08)
            val = int(max(-1.0, min(1.0, 0.25 * env * syllable * carrier)) * 32767)
            frames.extend(struct.pack("<h", val))
        w.writeframes(bytes(frames))
