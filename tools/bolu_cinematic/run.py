#!/usr/bin/env python3
"""Launch Bolu Cinematic Studio (Standalone Sandbox for 3D Pose, Sketch-to-Video & Voice)."""

from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parent
if str(ROOT_DIR) not in sys.path:
    sys.path.insert(0, str(ROOT_DIR))

from backend.server import create_server


def main() -> None:
    host = os.environ.get("BOLU_CINEMA_HOST", "127.0.0.1")
    port = int(os.environ.get("BOLU_CINEMA_PORT", "7865"))
    db_url = os.environ.get("BOLU_DB_URL")

    server, ctx = create_server(ROOT_DIR, host=host, port=port, db_url=db_url)
    actual_port = server.server_address[1]
    schema = ctx.schema_info

    print("=" * 64)
    print("  Bolu Cinematic Studio (Standalone Sandbox)")
    print(f"  URL:         http://{host}:{actual_port}")
    print(f"  Database:    {schema['backend']} ({len(schema['tables'])} tables ready)")
    print(f"  Default AI:  GRRNMAKE/Sunny (AXIM-OS)")
    print(f"  Video Core:  HunyuanVideo-1.5 (+ Local Motion Preview)")
    print("=" * 64)
    print("Press Ctrl+C to stop.")

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down Bolu Cinematic Studio...")
        server.shutdown()
        server.server_close()


if __name__ == "__main__":
    main()
