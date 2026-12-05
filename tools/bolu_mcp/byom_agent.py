#!/usr/bin/env python3
"""
Bolu Engine — Universal Bring-Your-Own-Model (BYOM) MCP Bridge
==============================================================
Connects ANY OpenAI-compatible AI model (Ollama local models, OpenAI,
OpenRouter, Groq, vLLM, or AXIM-OS inference server) directly to the
Bolu MCP server so non-coders can build and render games in plain English.

Zero third-party Python dependencies (pure stdlib urllib + subprocess).

Examples:
  # Local Ollama (free, private)
  BYOM_BASE_URL=http://localhost:11434/v1 BYOM_MODEL=qwen2.5:7b \
    python3 tools/bolu_mcp/byom_agent.py "Create a 2D cyberpunk arena game called Neon Pulse and render a preview"

  # OpenAI / OpenRouter / Custom API
  BYOM_BASE_URL=https://api.openai.com/v1 BYOM_API_KEY=sk-... BYOM_MODEL=gpt-4o-mini \
    python3 tools/bolu_mcp/byom_agent.py "Build a 3D world with a friendly merchant NPC and render it"
"""

import json
import os
import subprocess
import sys
import urllib.request
from pathlib import Path
from typing import Any, Dict, List

SERVER_PATH = Path(__file__).resolve().parent / "server.py"


class McpClient:
    def __init__(self) -> None:
        self.proc = subprocess.Popen(
            [sys.executable, str(SERVER_PATH)],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        self._id = 0
        self.request("initialize", {"protocolVersion": "2024-11-05", "capabilities": {}, "clientInfo": {"name": "bolu-byom", "version": "0.1.0"}})
        self.notify("notifications/initialized", {})

    def notify(self, method: str, params: Dict[str, Any]) -> None:
        assert self.proc.stdin is not None
        self.proc.stdin.write(json.dumps({"jsonrpc": "2.0", "method": method, "params": params}) + "\n")
        self.proc.stdin.flush()

    def request(self, method: str, params: Dict[str, Any]) -> Dict[str, Any]:
        self._id += 1
        assert self.proc.stdin is not None and self.proc.stdout is not None
        self.proc.stdin.write(json.dumps({"jsonrpc": "2.0", "id": self._id, "method": method, "params": params}) + "\n")
        self.proc.stdin.flush()
        line = self.proc.stdout.readline()
        return json.loads(line) if line else {}

    def list_tools_openai_format(self) -> List[Dict[str, Any]]:
        resp = self.request("tools/list", {})
        tools = resp.get("result", {}).get("tools", [])
        return [
            {
                "type": "function",
                "function": {
                    "name": t["name"],
                    "description": t.get("description", ""),
                    "parameters": t.get("inputSchema", {"type": "object", "properties": {}}),
                },
            }
            for t in tools
        ]

    def call_tool(self, name: str, arguments: Dict[str, Any]) -> str:
        resp = self.request("tools/call", {"name": name, "arguments": arguments})
        content = resp.get("result", {}).get("content", [])
        return content[0]["text"] if content else json.dumps(resp)

    def close(self) -> None:
        if self.proc.stdin:
            self.proc.stdin.close()
        self.proc.wait(timeout=5)


def chat_completion(base_url: str, api_key: str, model: str, messages: List[Dict[str, Any]], tools: List[Dict[str, Any]]) -> Dict[str, Any]:
    url = base_url.rstrip("/") + "/chat/completions"
    payload = json.dumps({"model": model, "messages": messages, "tools": tools}).encode("utf-8")
    headers = {"Content-Type": "application/json"}
    if api_key:
        headers["Authorization"] = f"Bearer {api_key}"
    req = urllib.request.Request(url, data=payload, headers=headers, method="POST")
    with urllib.request.urlopen(req, timeout=90) as resp:
        return json.loads(resp.read().decode("utf-8"))


def main() -> None:
    if len(sys.argv) < 2:
        print("Usage: python3 tools/bolu_mcp/byom_agent.py \"<describe the game you want to create or render>\"")
        sys.exit(1)

    prompt = " ".join(sys.argv[1:])
    base_url = os.environ.get("BYOM_BASE_URL", "http://localhost:11434/v1")
    api_key = os.environ.get("BYOM_API_KEY", os.environ.get("OPENAI_API_KEY", ""))
    model = os.environ.get("BYOM_MODEL", "qwen2.5:7b")

    mcp = McpClient()
    try:
        tools = mcp.list_tools_openai_format()
        messages: List[Dict[str, Any]] = [
            {
                "role": "system",
                "content": (
                    "You are the Bolu Engine No-Code Game Assistant powered by AXIM-OS. "
                    "Use the provided MCP tools to create projects, add NPCs/obstacles/collectibles, "
                    "seed NPC memory, import assets, and render GPU previews without requiring the user to write code."
                ),
            },
            {"role": "user", "content": prompt},
        ]

        for _ in range(6):
            res = chat_completion(base_url, api_key, model, messages, tools)
            msg = res["choices"][0]["message"]
            messages.append(msg)
            tool_calls = msg.get("tool_calls") or []
            if not tool_calls:
                print(msg.get("content", ""))
                break
            for tc in tool_calls:
                fn_name = tc["function"]["name"]
                fn_args = json.loads(tc["function"].get("arguments") or "{}")
                print(f"[Bolu MCP] Calling {fn_name}({json.dumps(fn_args)})")
                result_text = mcp.call_tool(fn_name, fn_args)
                print(f"[Bolu MCP] Result: {result_text}")
                messages.append({"role": "tool", "tool_call_id": tc["id"], "content": result_text})
    finally:
        mcp.close()


if __name__ == "__main__":
    main()
