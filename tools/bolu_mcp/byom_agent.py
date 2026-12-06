#!/usr/bin/env python3
"""
Bolu Engine — Universal Bring-Your-Own-Model (BYOM) MCP Bridge
==============================================================
Connects ANY OpenAI-compatible AI model (Ollama local models, OpenAI,
OpenRouter, Google Gemini, Groq, vLLM, or AXIM-OS inference server) directly
to the Bolu MCP server so creators can build, dress, and render games & cinema
scenes in plain English.

Zero third-party Python dependencies (pure stdlib urllib + subprocess).
"""

import json
import os
import subprocess
import sys
import urllib.error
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
        self.request(
            "initialize",
            {
                "protocolVersion": "2024-11-05",
                "capabilities": {},
                "clientInfo": {"name": "bolu-byom", "version": "0.1.0"},
            },
        )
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


def chat_completion(
    base_url: str,
    api_key: str,
    model: str,
    messages: List[Dict[str, Any]],
    tools: List[Dict[str, Any]],
) -> Dict[str, Any]:
    url = base_url.rstrip("/") + "/chat/completions"
    payload = json.dumps({"model": model, "messages": messages, "tools": tools}).encode("utf-8")
    headers = {"Content-Type": "application/json", "User-Agent": "BoluEngine-MCP/0.1.0"}
    if api_key:
        headers["Authorization"] = f"Bearer {api_key}"
    req = urllib.request.Request(url, data=payload, headers=headers, method="POST")
    with urllib.request.urlopen(req, timeout=45) as resp:
        return json.loads(resp.read().decode("utf-8"))


def test_connection(base_url: str, api_key: str, model: str) -> int:
    mcp = McpClient()
    try:
        tools = mcp.list_tools_openai_format()
        status_text = mcp.call_tool("bolu_check_axim_status", {})
        print(f"[Bolu MCP] Server OK ({len(tools)} tools loaded)")
        print(f"[Bolu MCP] AXIM-OS Status: {status_text}")
    finally:
        mcp.close()

    models_url = base_url.rstrip("/") + "/models"
    headers = {"User-Agent": "BoluEngine-MCP/0.1.0"}
    if api_key:
        headers["Authorization"] = f"Bearer {api_key}"
    req = urllib.request.Request(models_url, headers=headers, method="GET")
    try:
        with urllib.request.urlopen(req, timeout=8) as resp:
            print(f"[Bolu AI] Endpoint reachable ({resp.status}): {base_url} | Model: {model}")
            return 0
    except urllib.error.HTTPError as exc:
        if exc.code in (401, 403):
            print(
                f"[Bolu AI] Endpoint reached ({base_url}), but API key was rejected (HTTP {exc.code}). "
                "Update your API key in Editor Settings -> Bolu -> Mcp."
            )
        else:
            print(f"[Bolu AI] Endpoint returned HTTP {exc.code} for {models_url}. Model: {model}")
        return 0
    except (urllib.error.URLError, TimeoutError, OSError) as exc:
        reason = getattr(exc, "reason", exc)
        print(f"[Bolu AI] Local/Cloud AI endpoint not reachable ({base_url}: {reason}).")
        print(
            "[Bolu AI] Tip: Start Ollama (`ollama serve`) or enter your OpenAI / OpenRouter / Gemini API key "
            "in Editor Settings -> Bolu -> Mcp."
        )
        return 0


def run_offline_mcp_fallback(mcp: McpClient, proj_dir: str, base_url: str, reason: str) -> None:
    """When the user's LLM endpoint isn't started/configured yet, execute AXIM-OS MCP preview cleanly without crashing."""
    print(f"[Bolu AI] Model endpoint ({base_url}) is currently unreachable: {reason}")
    print(
        "[Bolu AI] Falling back to direct AXIM-OS MCP preview render "
        "(start Ollama or set an API key in Editor Settings -> Bolu -> Mcp for LLM scene authoring)."
    )
    if proj_dir and Path(proj_dir).is_dir():
        res_text = mcp.call_tool("bolu_render_preview", {"project_dir": proj_dir})
        print(f"[Bolu MCP] Direct Render Result: {res_text}")
    else:
        status_text = mcp.call_tool("bolu_check_axim_status", {})
        print(f"[Bolu MCP] AXIM-OS Status: {status_text}")


def main() -> None:
    base_url = os.environ.get("BYOM_BASE_URL", "http://localhost:11434/v1").strip() or "http://localhost:11434/v1"
    api_key = os.environ.get("BYOM_API_KEY", os.environ.get("OPENAI_API_KEY", "")).strip()
    model = os.environ.get("BYOM_MODEL", "qwen2.5:7b").strip() or "qwen2.5:7b"
    proj_dir = os.environ.get("BOLU_PROJECT_DIR", "").strip()

    if len(sys.argv) >= 2 and sys.argv[1] == "--test":
        sys.exit(test_connection(base_url, api_key, model))

    if len(sys.argv) < 2:
        print('Usage: python3 tools/bolu_mcp/byom_agent.py "<describe the game or cinema scene to create/render>"')
        sys.exit(1)

    prompt = " ".join(sys.argv[1:])

    mcp = McpClient()
    try:
        tools = mcp.list_tools_openai_format()
        messages: List[Dict[str, Any]] = [
            {
                "role": "system",
                "content": (
                    "You are the Bolu Engine No-Code Game & Cinema Assistant powered by AXIM-OS. "
                    "Use the provided MCP tools to create projects, add NPCs/obstacles/collectibles, "
                    "seed NPC memory, import assets, and render GPU previews without requiring the user to write code."
                ),
            },
            {"role": "user", "content": prompt},
        ]

        for _ in range(6):
            try:
                res = chat_completion(base_url, api_key, model, messages, tools)
            except urllib.error.HTTPError as exc:
                err_body = exc.read().decode("utf-8", errors="ignore")[:240]
                run_offline_mcp_fallback(mcp, proj_dir, base_url, f"HTTP {exc.code} {err_body}")
                return
            except (urllib.error.URLError, TimeoutError, OSError, json.JSONDecodeError) as exc:
                reason = str(getattr(exc, "reason", exc))
                run_offline_mcp_fallback(mcp, proj_dir, base_url, reason)
                return

            choices = res.get("choices") or []
            if not choices:
                print(f"[Bolu AI] Unexpected response from {model}: {json.dumps(res)[:300]}")
                return

            msg = choices[0]["message"]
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
