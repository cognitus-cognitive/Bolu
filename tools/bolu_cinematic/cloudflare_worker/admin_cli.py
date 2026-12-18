#!/usr/bin/env python3
"""Internal Operator CLI for Bolu Cloud AI Worker (NOT shipped to end users).

Lets you:
  1. Check worker health
  2. Link/update your hidden GCP or Colab GPU upstream behind Cloudflare (/v1/admin/gpu-upstream)
  3. Issue customer Bolu License Keys in D1 (/v1/admin/licenses/issue)
"""

from __future__ import annotations

import argparse
import json
import urllib.error
import urllib.request


def _call(url: str, method: str = "GET", payload: dict | None = None, admin_secret: str = "") -> dict:
    data = json.dumps(payload).encode("utf-8") if payload is not None else None
    headers = {"Accept": "application/json", "User-Agent": "BoluCinematicStudio/1.0"}
    if payload is not None:
        headers["Content-Type"] = "application/json"
    if admin_secret:
        headers["Authorization"] = f"Bearer {admin_secret}"
    req = urllib.request.Request(url, data=data, headers=headers, method=method)
    try:
        with urllib.request.urlopen(req, timeout=20) as resp:
            return json.loads(resp.read().decode("utf-8"))
    except urllib.error.HTTPError as exc:
        return {"error": f"HTTP {exc.code}", "body": exc.read().decode("utf-8", errors="ignore")}


def main() -> None:
    p = argparse.ArgumentParser(description="Bolu Cloud Worker Operator CLI")
    p.add_argument("--worker-url", required=True, help="https://bolu-cinematic-worker.<sub >.workers.dev")
    p.add_argument("--admin-secret", default="", help="Worker ADMIN_SECRET")

    sub = p.add_subparsers(dest="cmd", required=True)
    sub.add_parser("health")

    iss = sub.add_parser("issue-license")
    iss.add_argument("--email", default="")
    iss.add_argument("--tier", default="pro")
    iss.add_argument("--credits", type=int, default=1000)
    iss.add_argument("--key", default="")

    gpu = sub.add_parser("set-gpu-upstream")
    gpu.add_argument("--gpu-url", required=True, help="Hidden GCP or Colab GPU worker URL")
    gpu.add_argument("--gpu-token", default="", help="Optional Bearer token for the GPU upstream")

    args = p.parse_args()
    base = args.worker_url.rstrip("/")

    if args.cmd == "health":
        out = _call(f"{base}/health")
    elif args.cmd == "issue-license":
        out = _call(
            f"{base}/v1/admin/licenses/issue",
            method="POST",
            admin_secret=args.admin_secret,
            payload={
                "customer_email": args.email,
                "tier": args.tier,
                "monthly_credits": args.credits,
                **({"license_key": args.key} if args.key else {}),
            },
        )
    elif args.cmd == "set-gpu-upstream":
        out = _call(
            f"{base}/v1/admin/gpu-upstream",
            method="POST",
            admin_secret=args.admin_secret,
            payload={"gpu_upstream_url": args.gpu_url, "gpu_upstream_token": args.gpu_token},
        )
    else:
        out = {}

    print(json.dumps(out, indent=2))


if __name__ == "__main__":
    main()
