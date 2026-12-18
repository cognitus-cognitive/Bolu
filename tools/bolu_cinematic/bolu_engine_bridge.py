#!/usr/bin/env python3
"""
Bolu Engine <-> Bolu Cinematic Studio & Hosted Cloud AI Bridge
Invoked by BoluCinemaEditorPlugin (modules/axim_os/bolu_cinema_editor_plugin.cpp)
for in-engine Game Cutscene Video ($0.99/sec), Free Sunny Voice, Free AI Pictures,
Free LLM Scene Direction, Billing Status, and launching the full AI Cinematic Studio.
"""

from __future__ import annotations

import argparse
import base64
import json
import os
import subprocess
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

DEFAULT_CLOUD_URL = os.environ.get(
    "BOLU_CLOUD_URL",
    "https://bolu-cinematic-worker.support-team-461.workers.dev",
).rstrip("/")

STUDIO_PORT = int(os.environ.get("BOLU_STUDIO_PORT", "7865"))
STUDIO_URL = f"http://127.0.0.1:{STUDIO_PORT}"
VIDEO_PRICE_PER_SEC = 0.99


def _headers(license_key: str = "") -> dict[str, str]:
    h = {
        "Content-Type": "application/json",
        "User-Agent": "BoluEngine/1.0",
    }
    if license_key.strip():
        h["X-Bolu-License"] = license_key.strip()
        h["Authorization"] = f"Bearer {license_key.strip()}"
    return h


def _http_json(url: str, payload: dict | None = None, license_key: str = "", timeout: int = 120) -> tuple[int, dict, bytes]:
    data = json.dumps(payload).encode("utf-8") if payload is not None else None
    req = urllib.request.Request(
        url,
        data=data,
        headers=_headers(license_key),
        method="POST" if payload is not None else "GET",
    )
    try:
        with urllib.request.urlopen(req, timeout=timeout) as resp:
            raw = resp.read()
            ctype = resp.headers.get("Content-Type", "")
            if "application/json" in ctype:
                return resp.status, json.loads(raw.decode("utf-8", errors="replace")), raw
            return resp.status, {"content_type": ctype, "bytes": len(raw)}, raw
    except urllib.error.HTTPError as e:
        raw = e.read()
        try:
            body = json.loads(raw.decode("utf-8", errors="replace"))
        except Exception:
            body = {"error": raw.decode("utf-8", errors="replace")[:500]}
        return e.code, body, raw
    except Exception as e:
        return 0, {"error": str(e)}, b""


def cmd_launch_studio(args: argparse.Namespace) -> dict:
    # Check if already running
    status, _, _ = _http_json(f"{STUDIO_URL}/api/health", timeout=2)
    if status == 200:
        return {"ok": True, "url": STUDIO_URL, "already_running": True}

    studio_dir = Path(__file__).resolve().parent
    run_py = studio_dir / "run.py"
    if not run_py.exists():
        return {"ok": False, "error": f"Studio launcher not found at {run_py}"}

    kwargs: dict = {
        "cwd": str(studio_dir),
        "stdout": subprocess.DEVNULL,
        "stderr": subprocess.DEVNULL,
        "stdin": subprocess.DEVNULL,
    }
    if os.name != "nt":
        kwargs["start_new_session"] = True
    else:
        kwargs["creationflags"] = 0x00000008  # DETACHED_PROCESS

    subprocess.Popen([sys.executable, str(run_py)], **kwargs)

    for _ in range(25):
        time.sleep(0.25)
        st, _, _ = _http_json(f"{STUDIO_URL}/api/health", timeout=1)
        if st == 200:
            return {"ok": True, "url": STUDIO_URL, "already_running": False}

    return {"ok": True, "url": STUDIO_URL, "starting": True}


def cmd_voice(args: argparse.Namespace) -> dict:
    cloud_url = args.cloud_url.rstrip("/")
    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    status, body, raw = _http_json(
        f"{cloud_url}/v1/sunny/voice",
        payload={
            "text": args.text,
            "voice": args.voice,
            "speed": args.speed,
        },
        license_key=args.license_key,
        timeout=90,
    )
    if status == 200 and raw and ("audio/" in str(body.get("content_type", "")) or raw[:4] in (b"RIFF", b"ID3\x03", b"\xff\xfb")):
        out_path.write_bytes(raw)
        return {
            "ok": True,
            "path": str(out_path),
            "bytes": len(raw),
            "cost_usd": 0.0,
            "tier": "free",
            "voice": args.voice,
        }
    if status == 200 and isinstance(body, dict) and body.get("audio_b64"):
        audio_bytes = base64.b64decode(body["audio_b64"])
        out_path.write_bytes(audio_bytes)
        return {
            "ok": True,
            "path": str(out_path),
            "bytes": len(audio_bytes),
            "cost_usd": 0.0,
            "tier": "free",
            "voice": args.voice,
        }
    return {"ok": False, "status": status, "error": body.get("error") or str(body)[:400]}


def cmd_picture(args: argparse.Namespace) -> dict:
    cloud_url = args.cloud_url.rstrip("/")
    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    aspect_dims = {
        "16:9": (1024, 576),
        "9:16": (576, 1024),
        "1:1": (1024, 1024),
        "4:3": (1024, 768),
        "3:4": (768, 1024),
    }
    w, h = aspect_dims.get(args.aspect, (1024, 576))
    status, body, raw = _http_json(
        f"{cloud_url}/v1/cinema/frame",
        payload={
            "prompt": args.prompt,
            "model": args.style,
            "width": w,
            "height": h,
            "steps": 4,
        },
        license_key=args.license_key,
        timeout=90,
    )
    if status == 200 and isinstance(body, dict) and body.get("image_b64"):
        img_bytes = base64.b64decode(body["image_b64"])
        out_path.write_bytes(img_bytes)
        return {
            "ok": True,
            "path": str(out_path),
            "bytes": len(img_bytes),
            "cost_usd": 0.0,
            "tier": "free",
            "model": body.get("model", args.style),
        }
    if status == 200 and raw and ("image/" in str(body.get("content_type", "")) or raw[:2] == b"\xff\xd8" or raw[:4] == b"\x89PNG"):
        out_path.write_bytes(raw)
        return {
            "ok": True,
            "path": str(out_path),
            "bytes": len(raw),
            "cost_usd": 0.0,
            "tier": "free",
            "model": args.style,
        }
    return {"ok": False, "status": status, "error": body.get("error") or str(body)[:400]}


def cmd_video(args: argparse.Namespace) -> dict:
    cloud_url = args.cloud_url.rstrip("/")
    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    duration = max(1, min(15, int(args.duration)))
    est_cost = round(duration * VIDEO_PRICE_PER_SEC, 2)

    status, body, raw = _http_json(
        f"{cloud_url}/v1/generate",
        payload={
            "prompt": args.prompt,
            "duration": duration,
            "aspect": args.aspect,
            "resolution": args.resolution,
        },
        license_key=args.license_key,
        timeout=240,
    )
    if status == 200 and raw and ("video/" in str(body.get("content_type", "")) or b"ftyp" in raw[:32]):
        out_path.write_bytes(raw)
        return {
            "ok": True,
            "path": str(out_path),
            "bytes": len(raw),
            "duration": duration,
            "cost_usd": est_cost,
            "tier": "paid_video",
            "model": "alibaba/wan-3.0",
        }
    if status == 200 and isinstance(body, dict) and body.get("video_b64"):
        vid_bytes = base64.b64decode(body["video_b64"])
        out_path.write_bytes(vid_bytes)
        return {
            "ok": True,
            "path": str(out_path),
            "bytes": len(vid_bytes),
            "duration": duration,
            "cost_usd": est_cost,
            "tier": "paid_video",
            "model": body.get("model", "alibaba/wan-3.0"),
        }
    return {
        "ok": False,
        "status": status,
        "estimated_cost_usd": est_cost,
        "error": body.get("error") or str(body)[:400],
    }


def cmd_direct(args: argparse.Namespace) -> dict:
    cloud_url = args.cloud_url.rstrip("/")
    status, body, _ = _http_json(
        f"{cloud_url}/v1/sunny/direct",
        payload={"prompt": args.prompt, "aspect": args.aspect},
        license_key=args.license_key,
        timeout=45,
    )
    if status == 200 and isinstance(body, dict):
        return {
            "ok": True,
            "directed_prompt": body.get("directed_prompt") or body.get("prompt") or args.prompt,
            "cost_usd": 0.0,
            "tier": "free",
        }
    return {"ok": False, "status": status, "error": body.get("error") or str(body)[:400]}


def cmd_billing(args: argparse.Namespace) -> dict:
    cloud_url = args.cloud_url.rstrip("/")
    endpoint = "/v1/billing/status" if args.license_key.strip() else "/v1/billing/pricing"
    status, body, _ = _http_json(
        f"{cloud_url}{endpoint}",
        license_key=args.license_key,
        timeout=20,
    )
    if status == 200 and isinstance(body, dict):
        return {"ok": True, **body}
    return {"ok": False, "status": status, "error": body.get("error") or str(body)[:400]}


def main() -> int:
    parser = argparse.ArgumentParser(description="Bolu Engine AI Cinema Bridge")
    parser.add_argument("--cloud-url", default=DEFAULT_CLOUD_URL)
    parser.add_argument("--license-key", default=os.environ.get("BOLU_LICENSE_KEY", ""))
    sub = parser.add_subparsers(dest="cmd", required=True)

    sub.add_parser("launch-studio")

    p_v = sub.add_parser("voice")
    p_v.add_argument("--text", required=True)
    p_v.add_argument("--voice", default="sunny_narrator")
    p_v.add_argument("--speed", type=float, default=1.0)
    p_v.add_argument("--out", required=True)

    p_p = sub.add_parser("picture")
    p_p.add_argument("--prompt", required=True)
    p_p.add_argument("--aspect", default="16:9")
    p_p.add_argument("--style", default="flux")
    p_p.add_argument("--out", required=True)

    p_vid = sub.add_parser("video")
    p_vid.add_argument("--prompt", required=True)
    p_vid.add_argument("--duration", type=int, default=5)
    p_vid.add_argument("--aspect", default="16:9")
    p_vid.add_argument("--resolution", default="720P")
    p_vid.add_argument("--out", required=True)

    p_d = sub.add_parser("direct")
    p_d.add_argument("--prompt", required=True)
    p_d.add_argument("--aspect", default="16:9")

    sub.add_parser("billing")

    args = parser.parse_args()
    handlers = {
        "launch-studio": cmd_launch_studio,
        "voice": cmd_voice,
        "picture": cmd_picture,
        "video": cmd_video,
        "direct": cmd_direct,
        "billing": cmd_billing,
    }
    res = handlers[args.cmd](args)
    print(json.dumps(res, ensure_ascii=False))
    return 0 if res.get("ok") else 1


if __name__ == "__main__":
    raise SystemExit(main())
