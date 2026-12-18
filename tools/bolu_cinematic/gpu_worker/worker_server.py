#!/usr/bin/env python3
"""Open-Source GPU Speech-to-Video + Multi-Turn + Lip-Sync Worker for Bolu Cinematic Studio.

Runs on free Google Colab T4 GPUs (15 GB VRAM), L4 / RTX 3090 / 4090 (24 GB+),
or A100 / H100 workstations.

Capabilities:
  - True live-action temporal video diffusion (LTX-Video I2V on 15GB T4,
    HunyuanVideo-1.5 / Wan 2.1 on 24GB+ GPUs).
  - Multi-turn screenplay continuity: chains the last frame of Turn N into Turn N+1
    within each scene, and switches cleanly on new scene headings.
  - Real neural mouth lip-sync (Wav2Lip GAN) driven by Sunny's 24 kHz character voice WAVs,
    so speaking characters move their lips, jaw, and mouth in exact sync with Sunny's voice.
"""

from __future__ import annotations

import argparse
import base64
import gc
import io
import json
import os
import shutil
import subprocess
import tempfile
import threading
import uuid
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from typing import Any, Optional

from PIL import Image


SUPPORTED_MODELS = ("auto", "t4-s2v", "ltx-i2v", "hunyuan-1.5", "wan-1.3b")


def _cleanup_cuda() -> None:
    gc.collect()
    try:
        import torch  # type: ignore

        if torch.cuda.is_available():
            torch.cuda.empty_cache()
    except Exception:
        pass


def _decode_b64_image(b64_str: str, size: tuple[int, int]) -> Optional[Image.Image]:
    if not b64_str:
        return None
    try:
        raw = base64.b64decode(str(b64_str).split(",")[-1])
        return Image.open(io.BytesIO(raw)).convert("RGB").resize(size, Image.Resampling.LANCZOS)
    except Exception:
        return None


def _render_smooth_base_clip(init_image: Image.Image, out_mp4: Path, width: int, height: int, duration_sec: float, fps: int) -> Image.Image:
    """Create a crisp 24fps live-action base clip with gentle natural camera breathing from a hero still."""
    import math

    ffmpeg = shutil.which("ffmpeg") or "ffmpeg"
    base = init_image.convert("RGB").resize((width, height), Image.Resampling.LANCZOS)
    total_frames = max(16, int(round(duration_sec * fps)))
    frames_dir = out_mp4.parent / f"base_{out_mp4.stem}"
    frames_dir.mkdir(parents=True, exist_ok=True)
    last_frame = base
    for i in range(total_frames):
        t = i / float(max(1, total_frames - 1))
        # Subtle 3.5% breathing push-in + gentle horizontal drift so the face stays well-framed for Wav2Lip
        zoom = 1.0 + 0.035 * (0.5 - 0.5 * math.cos(math.pi * t))
        cw = max(16, int(round(width / zoom)))
        ch = max(16, int(round(height / zoom)))
        px = int(round((width - cw) * (0.45 + 0.1 * t)))
        py = int(round((height - ch) * 0.42))
        fr = base.crop((px, py, px + cw, py + ch)).resize((width, height), Image.Resampling.BILINEAR)
        fr.save(frames_dir / f"f_{i:05d}.jpg", format="JPEG", quality=92)
        last_frame = fr
    subprocess.run(
        [
            ffmpeg,
            "-y",
            "-framerate",
            str(fps),
            "-i",
            str(frames_dir / "f_%05d.jpg"),
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            str(out_mp4),
        ],
        check=True,
        capture_output=True,
    )
    shutil.rmtree(frames_dir, ignore_errors=True)
    return last_frame


def _run_neural_lipsync(
    video_path: Path,
    audio_path: Path,
    out_path: Path,
    wav2lip_dir: Path,
    checkpoint_path: Path,
) -> bool:
    """Apply Wav2Lip GAN neural mouth lip-sync to a live-action video clip."""
    infer_py = wav2lip_dir / "inference.py"
    if not (infer_py.exists() and checkpoint_path.exists()):
        return False
    try:
        proc = subprocess.run(
            [
                "python3",
                str(infer_py),
                "--checkpoint_path",
                str(checkpoint_path),
                "--face",
                str(video_path),
                "--audio",
                str(audio_path),
                "--outfile",
                str(out_path),
                "--pads",
                "0",
                "10",
                "0",
                "0",
                "--resize_factor",
                "1",
                "--nosmooth",
            ],
            cwd=str(wav2lip_dir),
            capture_output=True,
            text=True,
            timeout=180,
        )
        return proc.returncode == 0 and out_path.exists() and out_path.stat().st_size > 1024
    except Exception:
        return False


def _normalize_turn_mp4(video_path: Path, audio_path: Optional[Path], out_path: Path, fps: int) -> None:
    """Ensure every turn MP4 has uniform h264 video + 24 kHz AAC audio for seamless multi-turn concat."""
    ffmpeg = shutil.which("ffmpeg") or "ffmpeg"
    if audio_path and audio_path.exists():
        cmd = [
            ffmpeg,
            "-y",
            "-i",
            str(video_path),
            "-i",
            str(audio_path),
            "-map",
            "0:v:0",
            "-map",
            "1:a:0",
            "-r",
            str(fps),
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            "-c:a",
            "aac",
            "-ar",
            "24000",
            "-ac",
            "1",
            "-shortest",
            "-movflags",
            "+faststart",
            str(out_path),
        ]
    else:
        cmd = [
            ffmpeg,
            "-y",
            "-i",
            str(video_path),
            "-f",
            "lavfi",
            "-i",
            "anullsrc=channel_layout=mono:sample_rate=24000",
            "-map",
            "0:v:0",
            "-map",
            "1:a:0",
            "-r",
            str(fps),
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            "-c:a",
            "aac",
            "-ar",
            "24000",
            "-ac",
            "1",
            "-shortest",
            "-movflags",
            "+faststart",
            str(out_path),
        ]
    subprocess.run(cmd, check=True, capture_output=True)


def _concat_mp4_turns(turn_paths: list[Path], out_mp4: Path) -> None:
    """Concatenate normalized multi-turn MP4 segments into one continuous live-action film."""
    if len(turn_paths) == 1:
        shutil.copy2(turn_paths[0], out_mp4)
        return
    ffmpeg = shutil.which("ffmpeg") or "ffmpeg"
    concat_file = out_mp4.parent / "turns_concat.txt"
    concat_file.write_text(
        "\n".join(f"file '{p.as_posix()}'" for p in turn_paths),
        encoding="utf-8",
    )
    subprocess.run(
        [
            ffmpeg,
            "-y",
            "-f",
            "concat",
            "-safe",
            "0",
            "-i",
            str(concat_file),
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            "-c:a",
            "aac",
            "-ar",
            "24000",
            "-ac",
            "1",
            "-movflags",
            "+faststart",
            str(out_mp4),
        ],
        check=True,
        capture_output=True,
    )


class WorkerState:
    def __init__(
        self,
        video_model: str = "auto",
        hunyuan_dir: str = "tencent/HunyuanVideo-1.5",
        sunny_dir: str = "",
        token: str = "",
        video_dtype: str = "auto",
        download_sunny: bool = False,
        wav2lip_dir: str = "./Wav2Lip",
        wav2lip_ckpt: str = "./Wav2Lip/checkpoints/wav2lip_gan.pth",
    ) -> None:
        self.requested_model = video_model if video_model in SUPPORTED_MODELS else "auto"
        self.hunyuan_dir = hunyuan_dir
        self.sunny_dir = sunny_dir
        self.token = token
        self.video_dtype = video_dtype
        self.wav2lip_dir = Path(wav2lip_dir).resolve()
        self.wav2lip_ckpt = Path(wav2lip_ckpt).resolve()
        self._active_model_key: Optional[str] = None
        self._video_pipe = None
        self._sunny_model = None
        self.jobs: dict[str, dict[str, Any]] = {}
        self.jobs_lock = threading.Lock()
        self.jobs_dir = Path(tempfile.mkdtemp(prefix="bolu_s2v_jobs_"))

        if download_sunny and not self.sunny_dir:
            self.sunny_dir = self.ensure_sunny_downloaded()

    def lipsync_ready(self) -> bool:
        return (self.wav2lip_dir / "inference.py").exists() and self.wav2lip_ckpt.exists()

    def ensure_sunny_downloaded(self) -> str:
        from huggingface_hub import snapshot_download  # type: ignore

        local_dir = Path("./weights/GRRNMAKE_Sunny").resolve()
        local_dir.mkdir(parents=True, exist_ok=True)
        snapshot_download(repo_id="GRRNMAKE/Sunny", local_dir=str(local_dir))
        return str(local_dir)

    def get_gpu_info(self) -> dict[str, Any]:
        info: dict[str, Any] = {"torch": False, "cuda": False, "device_name": "none", "vram_total_gb": 0.0}
        try:
            import torch  # type: ignore

            info["torch"] = True
            info["cuda"] = bool(torch.cuda.is_available())
            if info["cuda"]:
                info["device_name"] = torch.cuda.get_device_name(0)
                free_b, total_b = torch.cuda.mem_get_info(0)
                info["vram_free_gb"] = round(free_b / (1024**3), 2)
                info["vram_total_gb"] = round(total_b / (1024**3), 2)
        except Exception as exc:
            info["error"] = str(exc)
        return info

    def resolve_model_choice(self, override: Optional[str] = None) -> str:
        choice = (override or self.requested_model or "auto").strip().lower()
        if choice not in SUPPORTED_MODELS:
            choice = "auto"
        if choice == "auto":
            vram = float(self.get_gpu_info().get("vram_total_gb") or 0.0)
            return "hunyuan-1.5" if vram >= 22.0 else "t4-s2v"
        return choice

    def load_video_pipe(self, model_key: str, has_image: bool):
        cache_key = f"{model_key}:{'i2v' if has_image else 't2v'}"
        if self._video_pipe is not None and self._active_model_key == cache_key:
            return self._video_pipe

        if self._video_pipe is not None:
            self._video_pipe = None
            _cleanup_cuda()

        import torch  # type: ignore
        import diffusers  # type: ignore

        vram_gb = float(self.get_gpu_info().get("vram_total_gb") or 0.0)
        if self.video_dtype == "bf16":
            dtype = torch.bfloat16
        elif self.video_dtype == "fp16":
            dtype = torch.float16
        else:
            dtype = torch.bfloat16 if (torch.cuda.is_available() and torch.cuda.is_bf16_supported()) else torch.float16

        if model_key == "ltx-i2v":
            PipeCls = (
                (getattr(diffusers, "LTXImageToVideoPipeline", None) if has_image else None)
                or getattr(diffusers, "LTXPipeline", None)
            )
            if PipeCls is None:
                raise RuntimeError("Installed diffusers lacks LTXPipeline / LTXImageToVideoPipeline.")
            pipe = PipeCls.from_pretrained("Lightricks/LTX-Video", torch_dtype=dtype)
        elif model_key == "wan-1.3b":
            PipeCls = getattr(diffusers, "WanPipeline", None) or getattr(diffusers, "WanImageToVideoPipeline", None)
            if PipeCls is None:
                raise RuntimeError("Installed diffusers lacks WanPipeline.")
            pipe = PipeCls.from_pretrained("Wan-AI/Wan2.1-T2V-1.3B-Diffusers", torch_dtype=dtype)
        else:
            PipeCls = getattr(diffusers, "HunyuanVideo15Pipeline", None) or getattr(
                diffusers, "HunyuanVideoPipeline", None
            )
            if PipeCls is None:
                raise RuntimeError("Installed diffusers lacks HunyuanVideo15Pipeline / HunyuanVideoPipeline.")
            repo = self.hunyuan_dir or "tencent/HunyuanVideo-1.5"
            pipe = PipeCls.from_pretrained(repo, torch_dtype=dtype)

        if vram_gb > 0 and vram_gb < 22.0 and model_key == "hunyuan-1.5" and hasattr(
            pipe, "enable_sequential_cpu_offload"
        ):
            pipe.enable_sequential_cpu_offload()
        elif hasattr(pipe, "enable_model_cpu_offload"):
            pipe.enable_model_cpu_offload()
        elif torch.cuda.is_available():
            pipe.to("cuda")

        if hasattr(pipe, "vae") and hasattr(pipe.vae, "enable_tiling"):
            pipe.vae.enable_tiling()

        self._video_pipe = pipe
        self._active_model_key = cache_key
        return pipe

    def render_turn_clip(
        self,
        *,
        prompt: str,
        init_image: Optional[Image.Image],
        audio_bytes: Optional[bytes],
        lip_sync: bool,
        model_key: str,
        width: int,
        height: int,
        duration_sec: float,
        fps: int,
        work_dir: Path,
        turn_idx: int,
    ) -> tuple[Path, Optional[Image.Image], bool]:
        """Generate one live-action video turn and apply neural mouth lip-sync when audio is present."""
        raw_mp4 = work_dir / f"turn_{turn_idx:02d}_raw.mp4"

        if model_key == "t4-s2v":
            hero = init_image or Image.new("RGB", (width, height), (20, 24, 32))
            last_frame = _render_smooth_base_clip(hero, raw_mp4, width, height, duration_sec, fps)
        else:
            from diffusers.utils import export_to_video  # type: ignore

            pipe = self.load_video_pipe(model_key, has_image=init_image is not None)
            num_frames = max(17, min(65, ((int(duration_sec * fps) - 1) // 8) * 8 + 1))
            kwargs: dict[str, Any] = {
                "prompt": prompt,
                "width": width,
                "height": height,
                "num_frames": num_frames,
                "num_inference_steps": 16 if model_key == "ltx-i2v" else 24,
            }
            if model_key == "ltx-i2v":
                kwargs["negative_prompt"] = "worst quality, inconsistent motion, blurry, jittery, distorted, static freeze"
            if init_image is not None:
                kwargs["image"] = init_image

            frames = pipe(**kwargs).frames[0]
            last_frame = frames[-1] if frames else init_image
            if last_frame is not None and not isinstance(last_frame, Image.Image):
                last_frame = Image.fromarray(last_frame).convert("RGB")
            export_to_video(frames, str(raw_mp4), fps=fps)

        audio_wav: Optional[Path] = None
        if audio_bytes:
            audio_wav = work_dir / f"turn_{turn_idx:02d}_voice.wav"
            audio_wav.write_bytes(audio_bytes)

        synced_mp4 = raw_mp4
        lipsync_applied = False
        if audio_wav and lip_sync and self.lipsync_ready():
            ls_out = work_dir / f"turn_{turn_idx:02d}_lipsync.mp4"
            if _run_neural_lipsync(raw_mp4, audio_wav, ls_out, self.wav2lip_dir, self.wav2lip_ckpt):
                synced_mp4 = ls_out
                lipsync_applied = True

        final_turn = work_dir / f"turn_{turn_idx:02d}_final.mp4"
        _normalize_turn_mp4(synced_mp4, audio_wav, final_turn, fps=fps)
        return final_turn, last_frame, lipsync_applied


def make_worker_handler(state: WorkerState):
    class WorkerHandler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def _authorized(self) -> bool:
            if not state.token:
                return True
            auth = self.headers.get("Authorization", "")
            return auth == f"Bearer {state.token}"

        def _send_json(self, payload: Any, status: int = 200) -> None:
            body = json.dumps(payload).encode("utf-8")
            self.send_response(status)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def _read_json(self) -> dict[str, Any]:
            length = int(self.headers.get("Content-Length", "0") or "0")
            return json.loads(self.rfile.read(length).decode("utf-8")) if length > 0 else {}

        def do_GET(self) -> None:
            if not self._authorized():
                return self._send_json({"error": "Unauthorized"}, status=401)
            if self.path == "/health":
                gpu = state.get_gpu_info()
                return self._send_json(
                    {
                        "status": "ok",
                        "worker": "bolu-gpu-s2v-worker",
                        "requested_model": state.requested_model,
                        "resolved_default_model": state.resolve_model_choice(),
                        "lipsync_ready": state.lipsync_ready(),
                        "multi_turn": True,
                        "async_jobs": True,
                        "gpu": gpu,
                    }
                )
            if self.path.startswith("/v1/video/jobs/"):
                rest = self.path[len("/v1/video/jobs/") :]
                if rest.endswith("/result.mp4"):
                    jid = rest[: -len("/result.mp4")]
                    with state.jobs_lock:
                        job = state.jobs.get(jid)
                    if not job or job.get("status") != "completed":
                        return self._send_json({"error": "Job result not ready"}, status=404)
                    mp4_path = Path(job["mp4_path"])
                    if not mp4_path.exists():
                        return self._send_json({"error": "Result file missing"}, status=404)
                    raw_mp4 = mp4_path.read_bytes()
                    self.send_response(HTTPStatus.OK)
                    self.send_header("Content-Type", "video/mp4")
                    self.send_header("X-Bolu-Backend", job.get("backend", "bolu_gpu_s2v"))
                    self.send_header("Content-Length", str(len(raw_mp4)))
                    self.end_headers()
                    self.wfile.write(raw_mp4)
                    return
                with state.jobs_lock:
                    job = state.jobs.get(rest)
                if not job:
                    return self._send_json({"error": "Job not found"}, status=404)
                return self._send_json(
                    {
                        "job_id": rest,
                        "status": job["status"],
                        "progress": job.get("progress", 0),
                        "message": job.get("message", ""),
                        "backend": job.get("backend", ""),
                        "error": job.get("error", ""),
                    }
                )
            return self._send_json({"error": "Not found"}, status=404)

        def _execute_render_job(self, body: dict[str, Any], jid: Optional[str] = None) -> tuple[bytes, str]:
            def _upd(pct: int, msg: str) -> None:
                if jid:
                    with state.jobs_lock:
                        if jid in state.jobs:
                            state.jobs[jid]["progress"] = pct
                            state.jobs[jid]["message"] = msg

            model_key = state.resolve_model_choice(body.get("worker_model"))
            fps = int(body.get("fps", 24))
            dur = float(body.get("duration_sec", 4.0))
            aspect = body.get("aspect_ratio", "16:9")

            if aspect == "9:16":
                w, h = (480, 704) if model_key == "ltx-i2v" else (480, 832)
            elif aspect == "1:1":
                w, h = (512, 512)
            else:
                w, h = (704, 480) if model_key == "ltx-i2v" else (832, 480)

            turns = body.get("turns") or []
            frames_b64 = body.get("frames_b64") or []
            global_audio_b64 = body.get("audio_b64") or ""

            with tempfile.TemporaryDirectory(prefix="bolu_gpu_s2v_") as td_str:
                td = Path(td_str)
                turn_mp4s: list[Path] = []
                prev_last_frame: Optional[Image.Image] = None
                lipsync_count = 0

                if turns:
                    total_t = min(8, len(turns))
                    for idx, t in enumerate(turns[:total_t]):
                        _upd(10 + int(75 * idx / max(1, total_t)), f"Rendering live-action turn {idx + 1}/{total_t} ({model_key} + LipSync)...")
                        t_prompt = str(t.get("prompt") or body.get("prompt") or "Live-action cinema shot")
                        t_dur = max(2.0, min(6.0, float(t.get("duration_sec") or 3.0)))
                        t_init = _decode_b64_image(t.get("init_frame_b64") or "", (w, h)) or prev_last_frame
                        if t_init is None and idx == 0 and frames_b64:
                            t_init = _decode_b64_image(frames_b64[0], (w, h))
                        t_audio = (
                            base64.b64decode(str(t["audio_b64"]).split(",")[-1])
                            if t.get("audio_b64")
                            else None
                        )
                        t_mp4, prev_last_frame, ls_ok = state.render_turn_clip(
                            prompt=t_prompt,
                            init_image=t_init,
                            audio_bytes=t_audio,
                            lip_sync=bool(t.get("lip_sync") or t_audio),
                            model_key=model_key,
                            width=w,
                            height=h,
                            duration_sec=t_dur,
                            fps=fps,
                            work_dir=td,
                            turn_idx=idx,
                        )
                        if ls_ok:
                            lipsync_count += 1
                        turn_mp4s.append(t_mp4)
                else:
                    _upd(20, f"Rendering live-action video ({model_key})...")
                    init_img = _decode_b64_image(frames_b64[0], (w, h)) if frames_b64 else None
                    aud_bytes = (
                        base64.b64decode(str(global_audio_b64).split(",")[-1])
                        if global_audio_b64
                        else None
                    )
                    t_mp4, _, ls_ok = state.render_turn_clip(
                        prompt=str(body.get("prompt") or "Photorealistic live-action cinematic shot"),
                        init_image=init_img,
                        audio_bytes=aud_bytes,
                        lip_sync=bool(aud_bytes),
                        model_key=model_key,
                        width=w,
                        height=h,
                        duration_sec=min(6.0, dur),
                        fps=fps,
                        work_dir=td,
                        turn_idx=0,
                    )
                    if ls_ok:
                        lipsync_count += 1
                    turn_mp4s.append(t_mp4)

                _upd(92, "Concatenating multi-turn speaking film...")
                final_mp4 = td / "bolu_s2v_final.mp4"
                _concat_mp4_turns(turn_mp4s, final_mp4)
                raw_mp4 = final_mp4.read_bytes()

            backend_tag = f"bolu_gpu_s2v ({model_key}+wav2lip:{lipsync_count}/{len(turn_mp4s)} turns)"
            return raw_mp4, backend_tag

        def do_POST(self) -> None:
            if not self._authorized():
                return self._send_json({"error": "Unauthorized"}, status=401)
            try:
                body = self._read_json()
                if self.path == "/v1/video/jobs":
                    jid = uuid.uuid4().hex[:12]
                    with state.jobs_lock:
                        state.jobs[jid] = {"status": "running", "progress": 5, "message": "Queued on Colab T4 GPU...", "backend": "", "error": ""}

                    def _bg() -> None:
                        try:
                            raw_mp4, backend_tag = self._execute_render_job(body, jid=jid)
                            out_file = state.jobs_dir / f"{jid}.mp4"
                            out_file.write_bytes(raw_mp4)
                            with state.jobs_lock:
                                state.jobs[jid].update({"status": "completed", "progress": 100, "message": "Completed", "backend": backend_tag, "mp4_path": str(out_file)})
                        except Exception as exc:
                            with state.jobs_lock:
                                state.jobs[jid].update({"status": "failed", "error": str(exc), "message": str(exc)})

                    threading.Thread(target=_bg, daemon=True).start()
                    return self._send_json({"job_id": jid, "status": "running"}, status=202)

                if self.path == "/v1/video/generate":
                    raw_mp4, backend_tag = self._execute_render_job(body, jid=None)
                    self.send_response(HTTPStatus.OK)
                    self.send_header("Content-Type", "video/mp4")
                    self.send_header("X-Bolu-Backend", backend_tag)
                    self.send_header("Content-Length", str(len(raw_mp4)))
                    self.end_headers()
                    self.wfile.write(raw_mp4)
                    return

                return self._send_json({"error": "Endpoint not found"}, status=404)
            except Exception as exc:
                return self._send_json({"error": str(exc)}, status=500)

    return WorkerHandler


def main() -> None:
    parser = argparse.ArgumentParser(description="Bolu Open-Source GPU Speech-to-Video + Multi-Turn + Lip-Sync Worker")
    parser.add_argument("--host", default="0.0.0.0")
    parser.add_argument("--port", type=int, default=8090)
    parser.add_argument("--video-model", default="auto", choices=SUPPORTED_MODELS)
    parser.add_argument("--hunyuan-dir", default="tencent/HunyuanVideo-1.5")
    parser.add_argument("--sunny-dir", default="")
    parser.add_argument("--download-sunny", action="store_true")
    parser.add_argument("--token", default="")
    parser.add_argument("--dtype", default="auto", choices=("auto", "fp16", "bf16"))
    parser.add_argument("--wav2lip-dir", default="./Wav2Lip")
    parser.add_argument("--wav2lip-ckpt", default="./Wav2Lip/checkpoints/wav2lip_gan.pth")
    args = parser.parse_args()

    state = WorkerState(
        video_model=args.video_model,
        hunyuan_dir=args.hunyuan_dir,
        sunny_dir=args.sunny_dir,
        token=args.token,
        video_dtype=args.dtype,
        download_sunny=args.download_sunny,
        wav2lip_dir=args.wav2lip_dir,
        wav2lip_ckpt=args.wav2lip_ckpt,
    )
    srv = ThreadingHTTPServer((args.host, args.port), make_worker_handler(state))
    print(
        f"Bolu GPU S2V Worker listening on http://{args.host}:{args.port} "
        f"(video={state.resolve_model_choice()}, lipsync_ready={state.lipsync_ready()})"
    )
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        srv.shutdown()
        srv.server_close()


if __name__ == "__main__":
    main()
