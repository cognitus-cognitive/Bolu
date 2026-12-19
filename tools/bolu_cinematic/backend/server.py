"""Local HTTP API and static/media server for Bolu Cinematic Studio."""

from __future__ import annotations

import base64
import json
import mimetypes
import re
import threading
import uuid
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from typing import Any, Optional
from urllib.parse import parse_qs, unquote, urlparse

from backend.config import get_bolu_cloud_url, is_license_required
from backend.db import Database
from backend.engines.bolu_cloud_engine import choreograph_with_bolu_cloud, verify_bolu_license
from backend.engines.sunny_engine import SunnyDirectorEngine, convert_audio_to_24k_wav
from backend.engines.video_engine import inspect_video_runtime, render_video_job
from backend.models_catalog import MODEL_CATALOG


mimetypes.add_type("application/javascript", ".js")
mimetypes.add_type("application/javascript", ".mjs")
mimetypes.add_type("video/mp4", ".mp4")
mimetypes.add_type("audio/wav", ".wav")


def _decode_data_url_bytes(data_url_or_b64: str) -> tuple[bytes, str]:
    text = (data_url_or_b64 or "").strip()
    ext = ".bin"
    if text.startswith("data:"):
        header, b64_part = text.split(",", 1)
        if "image/png" in header:
            ext = ".png"
        elif "image/jpeg" in header:
            ext = ".jpg"
        elif "audio/webm" in header:
            ext = ".webm"
        elif "audio/ogg" in header:
            ext = ".ogg"
        elif "audio/wav" in header:
            ext = ".wav"
        elif "audio/mp4" in header or "audio/m4a" in header:
            ext = ".m4a"
        return base64.b64decode(b64_part), ext
    return base64.b64decode(text), ext


class StudioContext:
    """Shared application state injected into request handlers."""

    def __init__(self, root_dir: Path, db_url: Optional[str] = None) -> None:
        self.root_dir = Path(root_dir).resolve()
        self.frontend_dir = self.root_dir / "frontend"
        self.data_dir = self.root_dir / "data"
        self.sketches_dir = self.data_dir / "sketches"
        self.voices_dir = self.data_dir / "voices"
        self.renders_dir = self.data_dir / "renders"
        for d in (self.sketches_dir, self.voices_dir, self.renders_dir):
            d.mkdir(parents=True, exist_ok=True)

        self.db = Database(self.root_dir, db_url=db_url)
        self.schema_info = self.db.init_schema()

    def rel_media_url(self, file_path: Path) -> str:
        rel = file_path.resolve().relative_to(self.data_dir.resolve())
        return "/media/" + rel.as_posix()

    def resolve_media_or_data_path(self, url_or_rel: str) -> Optional[Path]:
        if not url_or_rel:
            return None
        cleaned = url_or_rel.strip()
        if cleaned.startswith("/media/"):
            cleaned = cleaned[len("/media/") :]
        candidate = (self.data_dir / cleaned).resolve()
        if self.data_dir.resolve() not in candidate.parents and candidate != self.data_dir.resolve():
            return None
        return candidate

    def save_png_frames(self, frames_b64: list[str], prefix: str = "frame") -> list[Path]:
        saved: list[Path] = []
        batch_id = uuid.uuid4().hex[:10]
        for idx, item in enumerate(frames_b64):
            raw_bytes, ext = _decode_data_url_bytes(item)
            if ext == ".bin":
                ext = ".png"
            out = self.sketches_dir / f"{prefix}_{batch_id}_{idx:03d}{ext}"
            out.write_bytes(raw_bytes)
            saved.append(out)
        return saved


def _run_generation_worker(ctx: StudioContext, job_id: int) -> None:
    try:
        job = ctx.db.get_job(job_id)
        if not job:
            return
        settings = ctx.db.get_settings()
        cloud_url = get_bolu_cloud_url()
        lic_key = settings.get("bolu_license_key", "")

        ctx.db.update_job(job_id, status="running", progress=8, status_message="Preparing shot...")
        sunny = SunnyDirectorEngine(bolu_cloud_url=cloud_url, bolu_license_key=lic_key)
        frame_urls = json.loads(job["source_frames_json"] or "[]")
        frame_paths: list[Path] = []
        for u in frame_urls:
            p = ctx.resolve_media_or_data_path(u)
            if p and p.exists():
                frame_paths.append(p)

        voice_wav_path: Optional[Path] = None
        voice_duration = 0.0
        if job.get("voice_track_id"):
            vt = ctx.db.get_voice(int(job["voice_track_id"]))
            if vt:
                vp = ctx.resolve_media_or_data_path(vt["file_path"])
                if vp and vp.exists():
                    voice_wav_path = vp
                    voice_duration = float(vt.get("duration_sec") or 0.0)

        directed_prompt = job["prompt"]
        if job["video_engine"] == "storyboard_previz":
            directed_prompt = sunny.direct_shot(
                prompt=job["prompt"],
                input_kind=job["input_kind"],
                frame_count=max(1, len(frame_paths)),
                has_voice=bool(voice_wav_path),
            )["directed_prompt"]

        ctx.db.update_job(job_id, directed_prompt=directed_prompt, progress=16, status_message="Generating video...")

        out_mp4 = ctx.renders_dir / f"clip_{job_id}_{uuid.uuid4().hex[:8]}.mp4"
        out_thumb = ctx.renders_dir / f"thumb_{job_id}_{uuid.uuid4().hex[:8]}.jpg"

        def on_progress(pct: int, msg: str) -> None:
            ctx.db.update_job(job_id, progress=min(99, max(16, int(pct))), status_message=msg)

        result = render_video_job(
            frame_paths=frame_paths,
            input_kind=job["input_kind"],
            prompt=job["prompt"],
            directed_prompt=directed_prompt,
            video_engine=job["video_engine"],
            aspect_ratio=job["aspect_ratio"],
            duration_sec=float(job["duration_sec"]),
            fps=int(job["fps"]),
            out_mp4_path=out_mp4,
            out_thumb_path=out_thumb,
            voice_wav_path=voice_wav_path,
            voice_duration_sec=voice_duration,
            bolu_cloud_url=cloud_url,
            bolu_license_key=lic_key,
            require_license=is_license_required(),
            progress_cb=on_progress,
        )

        ctx.db.update_job(
            job_id,
            status="completed",
            progress=100,
            directed_prompt=result.get("directed_prompt") or directed_prompt,
            render_backend=result["render_backend"],
            duration_sec=result["duration_sec"],
            output_video_path=ctx.rel_media_url(out_mp4),
            thumbnail_path=ctx.rel_media_url(out_thumb) if out_thumb.exists() else "",
            status_message="Completed",
        )
    except Exception as exc:
        ctx.db.update_job(
            job_id,
            status="failed",
            error_message=str(exc),
            status_message=f"Failed: {exc}",
        )


def make_handler(ctx: StudioContext):
    """Create a ThreadingHTTPServer handler bound to StudioContext."""

    class BoluStudioHandler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def log_message(self, format: str, *args: Any) -> None:
            if args and str(args[1]).startswith(("4", "5")):
                super().log_message(format, *args)

        def _send_json(self, payload: Any, status: int = 200) -> None:
            body = json.dumps(payload).encode("utf-8")
            self.send_response(status)
            self.send_header("Content-Type", "application/json; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

        def _read_json_body(self) -> dict[str, Any]:
            length = int(self.headers.get("Content-Length", "0") or "0")
            if length <= 0:
                return {}
            raw = self.rfile.read(length)
            return json.loads(raw.decode("utf-8"))

        def _serve_file(self, file_path: Path, cache_control: str = "no-cache") -> None:
            if not file_path.exists() or not file_path.is_file():
                self._send_json({"error": "Not found"}, status=404)
                return

            ctype, _ = mimetypes.guess_type(str(file_path))
            ctype = ctype or "application/octet-stream"
            size = file_path.stat().st_size
            range_header = self.headers.get("Range")

            if range_header and size > 0:
                m = re.match(r"bytes=(\d+)-(\d*)", range_header.strip())
                if m:
                    start = int(m.group(1))
                    end = int(m.group(2)) if m.group(2) else size - 1
                    end = min(end, size - 1)
                    if start <= end:
                        chunk_len = end - start + 1
                        self.send_response(HTTPStatus.PARTIAL_CONTENT)
                        self.send_header("Content-Type", ctype)
                        self.send_header("Accept-Ranges", "bytes")
                        self.send_header("Content-Range", f"bytes {start}-{end}/{size}")
                        self.send_header("Content-Length", str(chunk_len))
                        self.send_header("Cache-Control", cache_control)
                        self.end_headers()
                        with file_path.open("rb") as f:
                            f.seek(start)
                            remaining = chunk_len
                            while remaining > 0:
                                buf = f.read(min(65536, remaining))
                                if not buf:
                                    break
                                self.wfile.write(buf)
                                remaining -= len(buf)
                        return

            self.send_response(HTTPStatus.OK)
            self.send_header("Content-Type", ctype)
            self.send_header("Accept-Ranges", "bytes")
            self.send_header("Content-Length", str(size))
            self.send_header("Cache-Control", cache_control)
            self.end_headers()
            with file_path.open("rb") as f:
                while True:
                    buf = f.read(65536)
                    if not buf:
                        break
                    self.wfile.write(buf)

        def do_GET(self) -> None:
            parsed = urlparse(self.path)
            path = unquote(parsed.path)
            qs = parse_qs(parsed.query)

            if path == "/api/health":
                settings = ctx.db.get_settings()
                vid_rt = inspect_video_runtime()
                return self._send_json(
                    {
                        "status": "ok",
                        "service": "bolu-cinematic-studio",
                        "database": ctx.db.get_schema_info(),
                        "license_required": is_license_required(),
                        "ffmpeg_available": vid_rt["ffmpeg_available"],
                    }
                )

            if path == "/api/models":
                settings = ctx.db.get_settings()
                return self._send_json(
                    {
                        "models": MODEL_CATALOG,
                        "active": {
                            "video_engine": settings.get("video_engine", "bolu_cinema"),
                        },
                    }
                )

            if path == "/api/projects":
                return self._send_json({"projects": ctx.db.list_projects()})

            if path == "/api/scenes":
                pid = int(qs["project_id"][0]) if "project_id" in qs else None
                return self._send_json({"scenes": ctx.db.list_scenes(pid)})

            if path == "/api/sketches":
                pid = int(qs["project_id"][0]) if "project_id" in qs else None
                return self._send_json({"sketches": ctx.db.list_sketches(pid)})

            if path == "/api/voices":
                pid = int(qs["project_id"][0]) if "project_id" in qs else None
                return self._send_json({"voices": ctx.db.list_voices(pid)})

            if path == "/api/jobs":
                pid = int(qs["project_id"][0]) if "project_id" in qs else None
                return self._send_json({"jobs": ctx.db.list_jobs(pid)})

            if path.startswith("/api/jobs/"):
                job_id_str = path[len("/api/jobs/") :]
                if job_id_str.isdigit():
                    job = ctx.db.get_job(int(job_id_str))
                    if not job:
                        return self._send_json({"error": "Job not found"}, status=404)
                    return self._send_json({"job": job})

            if path == "/api/settings":
                return self._send_json({"settings": ctx.db.get_settings()})

            if path.startswith("/media/"):
                target = ctx.resolve_media_or_data_path(path)
                if not target:
                    return self._send_json({"error": "Forbidden"}, status=403)
                return self._serve_file(target)

            rel_ui = "index.html" if path in ("/", "") else path.lstrip("/")
            candidate = (ctx.frontend_dir / rel_ui).resolve()
            if ctx.frontend_dir.resolve() not in candidate.parents and candidate != ctx.frontend_dir.resolve():
                return self._send_json({"error": "Forbidden"}, status=403)
            return self._serve_file(candidate)

        def do_POST(self) -> None:
            parsed = urlparse(self.path)
            path = unquote(parsed.path)
            try:
                body = self._read_json_body()
            except Exception as exc:
                return self._send_json({"error": f"Invalid JSON body: {exc}"}, status=400)

            try:
                if path == "/api/projects":
                    name = (body.get("name") or "").strip() or "Untitled Cinema Project"
                    proj = ctx.db.create_project(
                        name=name,
                        description=body.get("description", ""),
                        aspect_ratio=body.get("aspect_ratio", "16:9"),
                        fps=int(body.get("fps", 24)),
                    )
                    return self._send_json({"project": proj}, status=201)

                if path == "/api/scenes":
                    pid = int(body.get("project_id") or ctx.db.list_projects()[0]["id"])
                    preview_url = ""
                    if body.get("preview_png"):
                        saved = ctx.save_png_frames([body["preview_png"]], prefix="scene")
                        preview_url = ctx.rel_media_url(saved[0])
                    scene = ctx.db.save_scene(
                        project_id=pid,
                        name=(body.get("name") or "Untitled 3D Stage").strip(),
                        rig_data=body.get("rig", {}),
                        keyframes_data=body.get("keyframes", []),
                        camera_data=body.get("camera", {}),
                        preview_path=preview_url,
                        scene_id=body.get("id"),
                    )
                    return self._send_json({"scene": scene}, status=201)

                if path == "/api/sketches":
                    pid = int(body.get("project_id") or ctx.db.list_projects()[0]["id"])
                    frames_b64 = body.get("frames") or []
                    if not frames_b64:
                        return self._send_json({"error": "No sketch frames provided"}, status=400)
                    saved_paths = ctx.save_png_frames(frames_b64, prefix="sketch")
                    frame_urls = [ctx.rel_media_url(p) for p in saved_paths]
                    sketch = ctx.db.save_sketch(
                        project_id=pid,
                        name=(body.get("name") or "Storyboard Sketch").strip(),
                        frame_paths=frame_urls,
                        thumbnail_path=frame_urls[0],
                        width=int(body.get("width", 1280)),
                        height=int(body.get("height", 720)),
                    )
                    return self._send_json({"sketch": sketch, "frame_urls": frame_urls}, status=201)

                if path == "/api/voices/synthesize":
                    pid = int(body.get("project_id") or ctx.db.list_projects()[0]["id"])
                    text = (body.get("text") or "").strip()
                    profile = body.get("voice_profile", "sunny_warm")
                    name = (body.get("name") or f"Sunny Voice ({text[:22]})").strip()
                    settings = ctx.db.get_settings()
                    sunny = SunnyDirectorEngine(
                        bolu_cloud_url=get_bolu_cloud_url(),
                        bolu_license_key=settings.get("bolu_license_key", ""),
                    )
                    out_wav = ctx.voices_dir / f"sunny_{uuid.uuid4().hex[:10]}.wav"
                    meta = sunny.synthesize_voice(text=text, out_wav_path=out_wav, voice_profile=profile)
                    voice = ctx.db.save_voice(
                        project_id=pid,
                        name=name,
                        source="sunny_tts",
                        file_path=ctx.rel_media_url(out_wav),
                        transcript=text,
                        voice_profile=f"{profile} · {meta['backend']}",
                        sample_rate=meta["sample_rate"],
                        duration_sec=meta["duration_sec"],
                    )
                    return self._send_json({"voice": voice, "meta": meta}, status=201)

                if path == "/api/voices/upload":
                    pid = int(body.get("project_id") or ctx.db.list_projects()[0]["id"])
                    audio_data = body.get("audio_data") or ""
                    if not audio_data:
                        return self._send_json({"error": "Missing audio_data"}, status=400)
                    raw_bytes, ext = _decode_data_url_bytes(audio_data)
                    tmp_src = ctx.voices_dir / f"raw_{uuid.uuid4().hex[:10]}{ext}"
                    tmp_src.write_bytes(raw_bytes)
                    out_wav = ctx.voices_dir / f"mic_{uuid.uuid4().hex[:10]}.wav"
                    try:
                        meta = convert_audio_to_24k_wav(tmp_src, out_wav)
                    finally:
                        if tmp_src.exists():
                            tmp_src.unlink()
                    voice = ctx.db.save_voice(
                        project_id=pid,
                        name=(body.get("name") or "Microphone Recording").strip(),
                        source="mic_recording",
                        file_path=ctx.rel_media_url(out_wav),
                        transcript=body.get("transcript", ""),
                        voice_profile="mic_24khz",
                        sample_rate=meta["sample_rate"],
                        duration_sec=meta["duration_sec"],
                    )
                    return self._send_json({"voice": voice, "meta": meta}, status=201)

                if path == "/api/stage/choreograph":
                    settings = ctx.db.get_settings()
                    plan = choreograph_with_bolu_cloud(
                        cloud_url=get_bolu_cloud_url(),
                        license_key=settings.get("bolu_license_key", ""),
                        prompt=(body.get("prompt") or "").strip(),
                        character=(body.get("character") or "").strip(),
                        duration_sec=float(body.get("duration_sec") or 4.0),
                    )
                    return self._send_json({"ok": bool(plan), "plan": plan})

                if path == "/api/license/verify":
                    res = verify_bolu_license(
                        get_bolu_cloud_url(),
                        body.get("bolu_license_key", ""),
                    )
                    return self._send_json(res)

                if path == "/api/jobs/generate":
                    pid = int(body.get("project_id") or ctx.db.list_projects()[0]["id"])
                    settings = ctx.db.get_settings()
                    source_urls = list(body.get("frame_urls") or [])
                    inline_frames = body.get("frames_b64") or []
                    if inline_frames:
                        saved = ctx.save_png_frames(inline_frames, prefix=body.get("input_kind", "capture"))
                        source_urls.extend(ctx.rel_media_url(p) for p in saved)

                    voice_id = body.get("voice_track_id")
                    voice_id = int(voice_id) if voice_id not in (None, "", 0, "0") else None

                    job = ctx.db.create_job(
                        project_id=pid,
                        input_kind=body.get("input_kind", "sketch"),
                        prompt=(body.get("prompt") or "").strip() or "Cinematic animated sequence",
                        video_engine=body.get("video_engine") or settings.get("video_engine", "bolu_cinema"),
                        aspect_ratio=body.get("aspect_ratio") or settings.get("default_aspect_ratio", "16:9"),
                        duration_sec=float(body.get("duration_sec") or 4.0),
                        fps=int(body.get("fps") or settings.get("default_fps", "24")),
                        source_frames=source_urls,
                        voice_track_id=voice_id,
                    )
                    worker = threading.Thread(
                        target=_run_generation_worker,
                        args=(ctx, int(job["id"])),
                        daemon=True,
                    )
                    worker.start()
                    return self._send_json({"job": job}, status=202)

                return self._send_json({"error": "Endpoint not found"}, status=404)
            except Exception as exc:
                return self._send_json({"error": str(exc)}, status=500)

        def do_PUT(self) -> None:
            parsed = urlparse(self.path)
            path = unquote(parsed.path)
            try:
                body = self._read_json_body()
            except Exception as exc:
                return self._send_json({"error": f"Invalid JSON body: {exc}"}, status=400)
            if path == "/api/settings":
                allowed = {
                    k: v
                    for k, v in body.items()
                    if k in ("bolu_license_key", "video_engine", "default_aspect_ratio", "default_fps")
                }
                updated = ctx.db.update_settings(allowed)
                return self._send_json({"settings": updated})
            return self._send_json({"error": "Endpoint not found"}, status=404)

        def do_DELETE(self) -> None:
            parsed = urlparse(self.path)
            path = unquote(parsed.path)
            if path.startswith("/api/projects/"):
                pid_str = path[len("/api/projects/") :]
                if pid_str.isdigit():
                    ok = ctx.db.delete_project(int(pid_str))
                    return self._send_json({"deleted": ok})
            if path.startswith("/api/jobs/"):
                jid_str = path[len("/api/jobs/") :]
                if jid_str.isdigit():
                    job = ctx.db.get_job(int(jid_str))
                    ok = ctx.db.delete_job(int(jid_str))
                    if ok and job:
                        for media_key in ("output_video_path", "thumbnail_path"):
                            mp = ctx.resolve_media_or_data_path(job.get(media_key) or "")
                            if mp and mp.exists() and mp.is_file():
                                try:
                                    mp.unlink()
                                except OSError:
                                    pass
                    return self._send_json({"deleted": ok})
            if path.startswith("/api/voices/"):
                vid_str = path[len("/api/voices/") :]
                if vid_str.isdigit():
                    voice = ctx.db.get_voice(int(vid_str))
                    ok = ctx.db.delete_voice(int(vid_str))
                    if ok and voice:
                        mp = ctx.resolve_media_or_data_path(voice.get("file_path") or "")
                        if mp and mp.exists() and mp.is_file():
                            try:
                                mp.unlink()
                            except OSError:
                                pass
                    return self._send_json({"deleted": ok})
            return self._send_json({"error": "Not found"}, status=404)

    return BoluStudioHandler


def create_server(
    root_dir: Path,
    host: str = "127.0.0.1",
    port: int = 7865,
    db_url: Optional[str] = None,
) -> tuple[ThreadingHTTPServer, StudioContext]:
    """Initialize DB schema and create a ready-to-serve ThreadingHTTPServer."""
    ctx = StudioContext(root_dir=root_dir, db_url=db_url)
    handler_cls = make_handler(ctx)
    server = ThreadingHTTPServer((host, port), handler_cls)
    return server, ctx
