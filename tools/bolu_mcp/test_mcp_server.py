#!/usr/bin/env python3
"""
End-to-End Verification Suite for Bolu Engine MCP Server (BYOM / No-Code).
Exercises the real JSON-RPC 2.0 stdio transport and verifies all no-code tools:
  1. initialize + tools/list
  2. bolu_check_axim_status
  3. bolu_create_project
  4. bolu_add_entity
  5. bolu_configure_npc_memory
  6. bolu_render_preview (produces a real AXIM-OS GPU-rendered PNG)
"""

import json
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

SERVER = Path(__file__).resolve().parent / "server.py"


def send_recv(proc: subprocess.Popen, req: dict) -> dict:
    assert proc.stdin is not None and proc.stdout is not None
    proc.stdin.write(json.dumps(req) + "\n")
    proc.stdin.flush()
    line = proc.stdout.readline()
    assert line, "Server closed stdout unexpectedly"
    return json.loads(line)


def call_tool(proc: subprocess.Popen, req_id: int, name: str, args: dict) -> dict:
    resp = send_recv(proc, {"jsonrpc": "2.0", "id": req_id, "method": "tools/call", "params": {"name": name, "arguments": args}})
    assert not resp["result"].get("isError"), f"Tool {name} returned error: {resp}"
    return json.loads(resp["result"]["content"][0]["text"])


def main() -> None:
    tmp_dir = Path(tempfile.mkdtemp(prefix="bolu_mcp_test_"))
    proc = subprocess.Popen([sys.executable, str(SERVER)], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    try:
        # 1. Handshake
        init = send_recv(proc, {"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {"protocolVersion": "2024-11-05"}})
        assert init["result"]["serverInfo"]["name"] == "bolu-axim-mcp"

        tools_resp = send_recv(proc, {"jsonrpc": "2.0", "id": 2, "method": "tools/list", "params": {}})
        tool_names = [t["name"] for t in tools_resp["result"]["tools"]]
        assert len(tool_names) == 7, f"Expected 7 tools, got {tool_names}"

        # 2. AXIM-OS status
        status = call_tool(proc, 3, "bolu_check_axim_status", {})
        assert status["zero_cuda"] is True

        # 3. No-code project scaffold
        proj_dir = tmp_dir / "neon_quest"
        created = call_tool(proc, 4, "bolu_create_project", {
            "name": "Neon Quest",
            "template": "2d_arena",
            "theme_color": "#0A1024",
            "npc_name": "oracle_01",
            "npc_personality": "Mysterious cyber-oracle who remembers every player move",
            "output_dir": str(proj_dir),
        })
        assert created["created"] is True
        assert (proj_dir / "project.godot").is_file()
        assert (proj_dir / "scenes/main.tscn").is_file()
        assert (proj_dir / "scripts/game_controller.gd").is_file()

        # 4. No-code entity placement
        added = call_tool(proc, 5, "bolu_add_entity", {
            "project_dir": str(proj_dir),
            "entity_type": "collectible",
            "id": "plasma_gem",
            "x": 720,
            "y": 280,
            "value": 500,
        })
        assert added["added"] is True

        # 5. Persistent NPC memory seeding
        mem = call_tool(proc, 6, "bolu_configure_npc_memory", {
            "project_dir": str(proj_dir),
            "npc_id": "oracle_01",
            "memories": [
                "The player prefers stealth paths near the north wall.",
                "Never reveal the plasma gem vault unless asked twice.",
            ],
        })
        assert mem["stored"] == 2
        assert (proj_dir / "assets/npc_memory_seed.json").is_file()

        # 6. No-code AXIM-OS GPU preview render
        rendered = call_tool(proc, 7, "bolu_render_preview", {
            "project_dir": str(proj_dir),
            "width": 640,
            "height": 360,
        })
        assert rendered["rendered"] is True
        png_path = Path(rendered["preview_png"])
        assert png_path.is_file() and png_path.read_bytes()[:8] == b"\x89PNG\r\n\x1a\n"

        print("ALL BOLU MCP TESTS PASSED:")
        print(json.dumps({
            "tools_verified": tool_names,
            "axim_os_detected": status["axim_os_detected"],
            "render_backend": rendered["axim_gfx_backend"],
            "render_device": rendered["axim_gfx_device"],
            "preview_png_bytes": png_path.stat().st_size,
        }, indent=2))
    finally:
        if proc.stdin:
            proc.stdin.close()
        proc.wait(timeout=5)
        shutil.rmtree(tmp_dir, ignore_errors=True)


if __name__ == "__main__":
    main()
