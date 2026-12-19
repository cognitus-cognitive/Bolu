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
    "https://bolu.grrn.ng",
).rstrip("/")

STUDIO_PORT = int(os.environ.get("BOLU_STUDIO_PORT", "7865"))
STUDIO_URL = f"http://127.0.0.1:{STUDIO_PORT}"
VIDEO_PRICE_PER_SEC = 0.90


def _headers(license_key: str = "", account_email: str = "") -> dict[str, str]:
    h = {
        "Content-Type": "application/json",
        "User-Agent": "BoluEngine/1.0",
    }
    if license_key.strip():
        h["X-Bolu-License"] = license_key.strip()
        h["Authorization"] = f"Bearer {license_key.strip()}"
    if account_email.strip():
        h["X-Bolu-Account"] = account_email.strip().lower()
    return h


def _http_json(
    url: str,
    payload: dict | None = None,
    license_key: str = "",
    account_email: str = "",
    timeout: int = 120,
) -> tuple[int, dict, bytes]:
    data = json.dumps(payload).encode("utf-8") if payload is not None else None
    req = urllib.request.Request(
        url,
        data=data,
        headers=_headers(license_key, account_email),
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
            "customer_email": args.account,
        },
        license_key=args.license_key,
        account_email=args.account,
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


def cmd_assist(args: argparse.Namespace) -> dict:
    cloud_url = args.cloud_url.rstrip("/")
    content = ""
    if args.content_file:
        p = Path(args.content_file)
        if p.exists():
            content = p.read_text(encoding="utf-8", errors="replace")
    elif args.content:
        content = args.content
    status, body, _ = _http_json(
        f"{cloud_url}/v1/ai/assist",
        payload={"mode": args.mode, "prompt": args.prompt, "content": content},
        license_key=args.license_key,
        timeout=60,
    )
    if status == 200 and isinstance(body, dict) and body.get("ok"):
        return {
            "ok": True,
            "mode": args.mode,
            "text": body.get("text", ""),
            "cost_usd": 0.0,
            "tier": "free",
        }
    return {"ok": False, "status": status, "error": body.get("error") or str(body)[:400]}


def _get_machine_fingerprint() -> tuple[str, str, str]:
    import hashlib
    import platform
    import socket
    import uuid

    raw_id = ""
    sys_name = platform.system()
    if sys_name == "Darwin":
        try:
            out = subprocess.check_output(
                ["ioreg", "-rd1", "-c", "IOPlatformExpertDevice"],
                text=True,
                stderr=subprocess.DEVNULL,
                timeout=3,
            )
            for line in out.splitlines():
                if "IOPlatformUUID" in line and '"' in line:
                    raw_id = line.split('"')[-2].strip()
                    break
        except Exception:
            pass
    elif sys_name == "Linux":
        for p in ("/etc/machine-id", "/var/lib/dbus/machine-id"):
            if Path(p).exists():
                raw_id = Path(p).read_text(encoding="utf-8", errors="ignore").strip()
                break
    if not raw_id:
        raw_id = f"{uuid.getnode()}-{platform.node()}"
    fp = hashlib.sha256(f"bolu-hw-v1:{raw_id}".encode("utf-8")).hexdigest()[:40]
    return fp, socket.gethostname()[:80], f"{sys_name} {platform.machine()}"


def cmd_register(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/auth/register",
        payload={
            "email": args.email,
            "display_name": args.name,
            "password": args.password,
            "recovery_phrase": args.recovery_phrase,
        },
        timeout=30,
    )
    return {"ok": st in (200, 201), "status": st, **body}


def cmd_login(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/auth/login",
        payload={"email": args.email, "password": args.password},
        timeout=30,
    )
    return {"ok": st == 200, "status": st, **body}


def cmd_forgot_password(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/auth/forgot-password",
        payload={"email": args.email},
        timeout=30,
    )
    return {"ok": st == 200, "status": st, **body}


def cmd_reset_password(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/auth/reset-password",
        payload={
            "email": args.email,
            "username": args.username,
            "recovery_phrase": args.recovery_phrase,
            "new_password": args.new_password,
        },
        timeout=30,
    )
    return {"ok": st == 200, "status": st, **body}


def cmd_order_status(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/billing/order-status?order_id={args.order_id}",
        timeout=15,
    )
    return {"ok": st == 200, "status": st, **body}


def cmd_open_studio_app(args: argparse.Namespace) -> dict:
    launch_res = cmd_launch_studio(args)
    if not launch_res.get("ok"):
        return launch_res
    url = STUDIO_URL
    if getattr(args, "tab", ""):
        url = f"{STUDIO_URL}/?tab={args.tab}"
    chrome_bins = [
        "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
        "/Applications/Brave Browser.app/Contents/MacOS/Brave Browser",
        "/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge",
    ]
    for bin_path in chrome_bins:
        if Path(bin_path).exists():
            try:
                subprocess.Popen(
                    [bin_path, f"--app={url}", "--window-size=1440,900", "--new-window"],
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                    start_new_session=True,
                )
                return {"ok": True, "mode": "app_window", "url": url}
            except Exception:
                pass
    try:
        if sys.platform == "darwin":
            subprocess.Popen(["open", url], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        elif os.name == "nt":
            os.startfile(url)  # type: ignore[attr-defined]
        else:
            subprocess.Popen(["xdg-open", url], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        return {"ok": True, "mode": "system_browser", "url": url}
    except Exception as e:
        return {"ok": False, "error": str(e)}


def cmd_open_square_overlay(args: argparse.Namespace) -> dict:
    url = args.url.strip()
    if not url:
        return {"ok": False, "error": "Missing pay URL"}
    # Prefer compact chromeless --app overlay window (480x640) right over Bólú Desktop
    chrome_bins = [
        "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
        "/Applications/Brave Browser.app/Contents/MacOS/Brave Browser",
        "/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge",
    ]
    for bin_path in chrome_bins:
        if Path(bin_path).exists():
            try:
                subprocess.Popen(
                    [bin_path, f"--app={url}", "--window-size=480,640", "--new-window"],
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                    start_new_session=True,
                )
                return {"ok": True, "mode": "app_overlay", "url": url}
            except Exception:
                pass
    try:
        if sys.platform == "darwin":
            subprocess.Popen(["open", url], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        elif os.name == "nt":
            os.startfile(url)  # type: ignore[attr-defined]
        else:
            subprocess.Popen(["xdg-open", url], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        return {"ok": True, "mode": "system_browser", "url": url}
    except Exception as e:
        return {"ok": False, "error": str(e)}


def cmd_wallet(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/wallet/balance",
        license_key=args.license_key,
        account_email=args.account,
        timeout=20,
    )
    return {"ok": st == 200, "status": st, **body}


def cmd_checkout(args: argparse.Namespace) -> dict:
    payload: dict = {
        "kind": args.kind,
        "customer_email": args.account,
        "license_key": args.license_key,
    }
    if args.kind == "topup":
        payload["amount_usd"] = float(args.amount)
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/billing/checkout",
        payload=payload,
        license_key=args.license_key,
        account_email=args.account,
        timeout=30,
    )
    return {"ok": st == 200 and bool(body.get("checkout_url")), "status": st, **body}


def cmd_confirm(args: argparse.Namespace) -> dict:
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/billing/confirm",
        payload={"order_id": args.order_id},
        timeout=30,
    )
    return {"ok": st == 200 and bool(body.get("paid")), "status": st, **body}


def cmd_activate_license(args: argparse.Namespace) -> dict:
    fp, host, plat = _get_machine_fingerprint()
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/license/activate",
        payload={"license_key": args.license_key, "fingerprint": fp, "hostname": host, "platform": plat},
        license_key=args.license_key,
        timeout=30,
    )
    return {"ok": st == 200 and bool(body.get("activated")), "status": st, "fingerprint": fp, **body}


def cmd_verify_license(args: argparse.Namespace) -> dict:
    fp, _, _ = _get_machine_fingerprint()
    st, body, _ = _http_json(
        f"{args.cloud_url.rstrip('/')}/v1/license/verify",
        payload={"license_key": args.license_key, "fingerprint": fp},
        license_key=args.license_key,
        timeout=30,
    )
    return {"ok": st == 200 and bool(body.get("valid")), "status": st, "fingerprint": fp, **body}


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
    parser.add_argument("--account", default=os.environ.get("BOLU_ACCOUNT_EMAIL", ""))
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

    p_a = sub.add_parser("assist")
    p_a.add_argument("--mode", default="story_write")
    p_a.add_argument("--prompt", default="")
    p_a.add_argument("--content", default="")
    p_a.add_argument("--content-file", default="")

    p_reg = sub.add_parser("register")
    p_reg.add_argument("--email", required=True)
    p_reg.add_argument("--name", required=True)
    p_reg.add_argument("--password", required=True)
    p_reg.add_argument("--recovery-phrase", default="")

    p_log = sub.add_parser("login")
    p_log.add_argument("--email", required=True)
    p_log.add_argument("--password", required=True)

    p_fp = sub.add_parser("forgot-password")
    p_fp.add_argument("--email", required=True)

    p_rp = sub.add_parser("reset-password")
    p_rp.add_argument("--email", required=True)
    p_rp.add_argument("--username", required=True)
    p_rp.add_argument("--recovery-phrase", required=True)
    p_rp.add_argument("--new-password", required=True)

    sub.add_parser("wallet")

    p_co = sub.add_parser("checkout")
    p_co.add_argument("--kind", default="topup")
    p_co.add_argument("--amount", type=float, default=5.0)

    p_cf = sub.add_parser("confirm")
    p_cf.add_argument("--order-id", required=True)

    p_os = sub.add_parser("order-status")
    p_os.add_argument("--order-id", required=True)

    p_ov = sub.add_parser("open-square-overlay")
    p_ov.add_argument("--url", required=True)

    p_sa = sub.add_parser("open-studio-app")
    p_sa.add_argument("--tab", default="")

    sub.add_parser("activate-license")
    sub.add_parser("verify-license")

    sub.add_parser("billing")

    args = parser.parse_args()
    handlers = {
        "launch-studio": cmd_launch_studio,
        "voice": cmd_voice,
        "picture": cmd_picture,
        "video": cmd_video,
        "direct": cmd_direct,
        "assist": cmd_assist,
        "register": cmd_register,
        "login": cmd_login,
        "forgot-password": cmd_forgot_password,
        "reset-password": cmd_reset_password,
        "wallet": cmd_wallet,
        "checkout": cmd_checkout,
        "confirm": cmd_confirm,
        "order-status": cmd_order_status,
        "open-square-overlay": cmd_open_square_overlay,
        "open-studio-app": cmd_open_studio_app,
        "activate-license": cmd_activate_license,
        "verify-license": cmd_verify_license,
        "billing": cmd_billing,
    }
    res = handlers[args.cmd](args)
    print(json.dumps(res, ensure_ascii=False))
    return 0 if res.get("ok") else 1


if __name__ == "__main__":
    raise SystemExit(main())
