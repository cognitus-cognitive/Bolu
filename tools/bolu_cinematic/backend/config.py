"""Internal backend endpoint configuration (hidden from end users).

Set BOLU_CLOUD_URL at packaging/deployment time (or via environment variable) to point
all end-user studio requests at your deployed Bolu Cloudflare Worker.
Set BOLU_REQUIRE_LICENSE=true when going to production billing.
"""

from __future__ import annotations

import os


DEFAULT_BOLU_CLOUD_URL = "https://bolu-cinematic-worker.support-team-461.workers.dev"


def get_bolu_cloud_url() -> str:
    """Return the internal Bolu Cloud Worker base URL."""
    return (os.environ.get("BOLU_CLOUD_URL") or DEFAULT_BOLU_CLOUD_URL).strip().rstrip("/")


def is_license_required() -> bool:
    """Return whether customer licensing is enforced (disabled by default for testing)."""
    return (os.environ.get("BOLU_REQUIRE_LICENSE") or "false").strip().lower() == "true"
