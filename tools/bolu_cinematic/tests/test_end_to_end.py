#!/usr/bin/env python3
"""End-to-end verification for Bolu Cinematic Studio (Open Testing Mode — Zero License Required)."""

from __future__ import annotations

import base64
import io
import json
import os
import subprocess
import sys
import tempfile
import threading
import time
import unittest
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from PIL import Image, ImageDraw

ROOT_DIR = Path(__file__).resolve().parent.parent
if str(ROOT_DIR) not in sys.path:
    sys.path.insert(0, str(ROOT_DIR))

from backend.db import translate_schema_for_postgres  # noqa: E402
from backend.server import create_server  # noqa: E402


def _make_test_png_b64(color: tuple[int, int, int], label: str) -> str:
    img = Image.new("RGB", (640, 360), color)
    draw = ImageDraw.Draw(img)
    draw.rectangle((40, 40, 600, 320), outline=(220, 170, 80), width=4)
    draw.text((80, 160), label, fill=(240, 240, 240))
    buf = io.BytesIO()
    img.save(buf, format="PNG")
    return "data:image/png;base64," + base64.b64encode(buf.getvalue()).decode("ascii")


def _make_sample_png_b64_raw() -> str:
    img = Image.new("RGB", (640, 360), (26, 42, 66))
    draw = ImageDraw.Draw(img)
    draw.ellipse((240, 80, 400, 240), fill=(212, 148, 66))
    buf = io.BytesIO()
    img.save(buf, format="PNG")
    return base64.b64encode(buf.getvalue()).decode("ascii")


def _make_sample_wav_bytes(tmp_dir: Path) -> bytes:
    wav_p = tmp_dir / "cloud_sample.wav"
    subprocess.run(
        [
            "ffmpeg",
            "-y",
            "-f",
            "lavfi",
            "-i",
            "sine=frequency=440:duration=1.2",
            "-ar",
            "24000",
            "-ac",
            "1",
            str(wav_p),
        ],
        check=True,
        capture_output=True,
    )
    return wav_p.read_bytes()


def _make_sample_mp4_bytes(tmp_dir: Path) -> bytes:
    mp4 = tmp_dir / "gpu_sample.mp4"
    subprocess.run(
        [
            "ffmpeg",
            "-y",
            "-f",
            "lavfi",
            "-i",
            "color=c=#1e3a5f:s=640x360:d=2.0:r=24",
            "-c:v",
            "libx264",
            "-pix_fmt",
            "yuv420p",
            str(mp4),
        ],
        check=True,
        capture_output=True,
    )
    return mp4.read_bytes()


class BoluCinematicE2ETest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.tmp = tempfile.TemporaryDirectory(prefix="bolu_e2e_")
        cls.work_root = Path(cls.tmp.name)
        (cls.work_root / "frontend").symlink_to(ROOT_DIR / "frontend")

        cls.sample_mp4_bytes = _make_sample_mp4_bytes(cls.work_root)
        cls.sample_png_b64 = _make_sample_png_b64_raw()
        cls.sample_wav_bytes = _make_sample_wav_bytes(cls.work_root)
        cls.cloud_mode = "gpu_mp4"

        class MockUnifiedBoluCloudWorker(BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def do_GET(self):
                if self.path == "/health":
                    body = json.dumps(
                        {
                            "status": "ok",
                            "gpu_upstream_active": cls.cloud_mode == "gpu_mp4",
                            "video_gateway_active": False,
                        }
                    ).encode()
                    self.send_response(200)
                    self.send_header("Content-Type", "application/json")
                    self.send_header("Content-Length", str(len(body)))
                    self.end_headers()
                    self.wfile.write(body)
                else:
                    self.send_response(404)
                    self.end_headers()

            def do_POST(self):
                length = int(self.headers.get("Content-Length", "0") or "0")
                raw_req = self.rfile.read(length)
                req_json = json.loads(raw_req.decode("utf-8")) if raw_req else {}

                # Zero license required during testing
                if self.path == "/v1/sunny/voice":
                    self.send_response(200)
                    self.send_header("Content-Type", "audio/wav")
                    self.send_header("Content-Length", str(len(cls.sample_wav_bytes)))
                    self.end_headers()
                    self.wfile.write(cls.sample_wav_bytes)
                elif self.path == "/v1/sunny/direct":
                    body = json.dumps({"directed_prompt": "Bolu Cloud Sunny directed shot."}).encode()
                    self.send_response(200)
                    self.send_header("Content-Type", "application/json")
                    self.send_header("Content-Length", str(len(body)))
                    self.end_headers()
                    self.wfile.write(body)
                elif self.path == "/v1/cinema/frame":
                    png_raw = base64.b64decode(cls.sample_png_b64)
                    self.send_response(200)
                    self.send_header("Content-Type", "image/png")
                    self.send_header("Content-Length", str(len(png_raw)))
                    self.end_headers()
                    self.wfile.write(png_raw)
                elif self.path == "/v1/generate":
                    style = req_json.get("style", "flux")
                    if cls.cloud_mode == "gpu_mp4" and style != "img2img":
                        self.send_response(200)
                        self.send_header("Content-Type", "video/mp4")
                        self.send_header("Content-Length", str(len(cls.sample_mp4_bytes)))
                        self.end_headers()
                        self.wfile.write(cls.sample_mp4_bytes)
                    else:
                        body = json.dumps(
                            {
                                "mode": "cinema_frames",
                                "backend": f"bolu_cloud_ai ({style})",
                                "directed_prompt": "Bolu Cloud Sunny directed shot.",
                                "frames_b64": [cls.sample_png_b64, cls.sample_png_b64],
                            }
                        ).encode()
                        self.send_response(200)
                        self.send_header("Content-Type", "application/json")
                        self.send_header("Content-Length", str(len(body)))
                        self.end_headers()
                        self.wfile.write(body)
                else:
                    self.send_response(404)
                    self.end_headers()

        cls.mock_cloud_srv = ThreadingHTTPServer(("127.0.0.1", 0), MockUnifiedBoluCloudWorker)
        cls.mock_cloud_url = f"http://127.0.0.1:{cls.mock_cloud_srv.server_address[1]}"
        cls.mock_cloud_thread = threading.Thread(target=cls.mock_cloud_srv.serve_forever, daemon=True)
        cls.mock_cloud_thread.start()

        cls._prev_env = os.environ.get("BOLU_CLOUD_URL")
        os.environ["BOLU_CLOUD_URL"] = cls.mock_cloud_url

        cls.server, cls.ctx = create_server(cls.work_root, host="127.0.0.1", port=0)
        cls.port = cls.server.server_address[1]
        cls.base_url = f"http://127.0.0.1:{cls.port}"
        cls.thread = threading.Thread(target=cls.server.serve_forever, daemon=True)
        cls.thread.start()

    @classmethod
    def tearDownClass(cls) -> None:
        if cls._prev_env is None:
            os.environ.pop("BOLU_CLOUD_URL", None)
        else:
            os.environ["BOLU_CLOUD_URL"] = cls._prev_env
        cls.mock_cloud_srv.shutdown()
        cls.mock_cloud_srv.server_close()
        cls.server.shutdown()
        cls.server.server_close()
        cls.tmp.cleanup()

    def _req(self, method: str, path: str, body: dict | None = None) -> tuple[int, dict]:
        data = json.dumps(body).encode("utf-8") if body is not None else None
        headers = {"Content-Type": "application/json"} if body is not None else {}
        req = urllib.request.Request(self.base_url + path, data=data, headers=headers, method=method)
        with urllib.request.urlopen(req, timeout=20) as resp:
            return resp.status, json.loads(resp.read().decode("utf-8"))

    def _wait_job(self, job_id: int) -> dict:
        for _ in range(120):
            _, poll = self._req("GET", f"/api/jobs/{job_id}")
            job = poll["job"]
            if job["status"] in ("completed", "failed"):
                return job
            time.sleep(0.25)
        self.fail(f"Job {job_id} timed out")

    def test_01_postgres_ddl_translation(self) -> None:
        raw_sql = (ROOT_DIR / "backend" / "schema.sql").read_text(encoding="utf-8")
        pg_sql = translate_schema_for_postgres(raw_sql)
        self.assertIn("SERIAL PRIMARY KEY", pg_sql)
        self.assertNotIn("AUTOINCREMENT", pg_sql.upper())
        self.assertIn("DOUBLE PRECISION", pg_sql)

    def test_02_health_and_creator_catalog(self) -> None:
        status, data = self._req("GET", "/api/health")
        self.assertEqual(status, 200)
        self.assertEqual(data["service"], "bolu-cinematic-studio")
        self.assertFalse(data["license_required"])
        self.assertNotIn(self.mock_cloud_url, json.dumps(data))

        _, cat = self._req("GET", "/api/models")
        models = cat["models"]
        self.assertEqual(len(models), 5)

    def test_03_open_cloud_voice_and_gpu_mp4_mode(self) -> None:
        _, p_res = self._req("POST", "/api/projects", {"name": "Open Testing GPU"})
        pid = p_res["project"]["id"]

        # Synthesize voice with ZERO license key
        _, v_res = self._req(
            "POST",
            "/api/voices/synthesize",
            {"project_id": pid, "name": "Cloud Voice", "text": "Action!", "voice_profile": "sunny_warm"},
        )
        self.assertEqual(v_res["meta"]["backend"], "bolu_cloud_voice_24khz")

        self.__class__.cloud_mode = "gpu_mp4"
        _, j_gpu = self._req(
            "POST",
            "/api/jobs/generate",
            {
                "project_id": pid,
                "input_kind": "stage_3d",
                "prompt": "Hero enters",
                "video_engine": "bolu_cinema",
                "duration_sec": 2.0,
                "voice_track_id": v_res["voice"]["id"],
                "frames_b64": [_make_test_png_b64((20, 30, 45), "3D Frame")],
            },
        )
        res_gpu = self._wait_job(j_gpu["job"]["id"])
        self.assertEqual(res_gpu["status"], "completed", msg=res_gpu.get("error_message"))
        self.assertEqual(res_gpu["render_backend"], "bolu_cloud_gpu")

        mp4_path = self.ctx.resolve_media_or_data_path(res_gpu["output_video_path"])
        probe_mp4 = subprocess.run(
            ["ffprobe", "-v", "error", "-show_entries", "stream=codec_type,codec_name", "-of", "json", str(mp4_path)],
            capture_output=True,
            text=True,
            check=True,
        )
        codecs = {s["codec_type"]: s["codec_name"] for s in json.loads(probe_mp4.stdout)["streams"]}
        self.assertEqual(codecs.get("video"), "h264")
        self.assertEqual(codecs.get("audio"), "aac")

    def test_04_open_cloud_frames_and_previz(self) -> None:
        _, p_res = self._req("POST", "/api/projects", {"name": "Open Testing Frames"})
        pid = p_res["project"]["id"]

        self.__class__.cloud_mode = "cinema_frames"
        _, j_cf = self._req(
            "POST",
            "/api/jobs/generate",
            {
                "project_id": pid,
                "input_kind": "sketch",
                "prompt": "Sci-fi sketch turn",
                "video_engine": "bolu_sketch_cinema",
                "duration_sec": 2.5,
                "frames_b64": [_make_test_png_b64((240, 236, 225), "Sketch")],
            },
        )
        res_cf = self._wait_job(j_cf["job"]["id"])
        self.assertEqual(res_cf["status"], "completed", msg=res_cf.get("error_message"))
        self.assertIn("bolu_cloud_pose_motion", res_cf["render_backend"])

        # Long multi-chunk voice test (>480 chars -> concatenates multiple 1.2s mock chunks)
        long_text = (
            "Sentence one sets up the dark harbor scene with dramatic golden light across the water. " * 7
        ).strip()
        _, v_long = self._req(
            "POST",
            "/api/voices/synthesize",
            {"project_id": pid, "name": "Long Narration", "text": long_text, "voice_profile": "sunny_narrator"},
        )
        self.assertEqual(v_long["meta"]["backend"], "bolu_cloud_voice_24khz")
        self.assertGreater(v_long["voice"]["duration_sec"], 2.0)
        self.assertGreaterEqual(v_long["meta"].get("chunks", 1), 2)

        _, j_pv = self._req(
            "POST",
            "/api/jobs/generate",
            {
                "project_id": pid,
                "input_kind": "sketch",
                "prompt": "Manual animatic",
                "video_engine": "storyboard_previz",
                "duration_sec": 2.0,
                "frames_b64": [_make_test_png_b64((240, 236, 225), "Sketch 1")],
            },
        )
        res_pv = self._wait_job(j_pv["job"]["id"])
        self.assertEqual(res_pv["status"], "completed", msg=res_pv.get("error_message"))
        self.assertEqual(res_pv["render_backend"], "storyboard_previz (no_ai)")


if __name__ == "__main__":
    unittest.main(verbosity=2)
