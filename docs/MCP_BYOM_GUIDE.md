# Bolu MCP Server — Bring Your Own Model (BYOM) & No-Code Creation

**No coding or render-pipeline experience required.**

The **Bolu MCP Server** (`tools/bolu_mcp/server.py`) implements the standard **Model Context Protocol (MCP `2024-11-05`)** over `stdio` with **zero third-party Python dependencies**. Connect **any AI model you already use** — Claude Desktop, Cursor, Windsurf, Antigravity, Ollama (local models), OpenAI, Gemini, or OpenRouter — and describe the game you want in plain English.

Your model calls Bolu's MCP tools to scaffold 2D/3D projects, place NPCs and obstacles, import Aseprite/GIMP/Houdini/DAW/Tiled/LDtk assets, seed persistent AXIM NPC memories, and render GPU previews directly via **AXIM-OS** (Vulkan/Metal, zero CUDA).

---

## Available No-Code MCP Tools

| Tool | What It Does (Plain English) |
| :--- | :--- |
| `bolu_check_axim_status` | Verifies AXIM-OS runtime, GPU backend (`Metal`/`Vulkan`), license status, and Bolu Editor readiness |
| `bolu_create_project` | Generates a full playable 2D Arena, 2D Platformer, or 3D World project with AXIM-OS + NPC memory pre-wired |
| `bolu_add_entity` | Places NPCs, collectibles, obstacles, or player spawns into the level without touching code |
| `bolu_import_asset` | Imports & inspects **Aseprite** (`.ase`/`.aseprite`), **GIMP** (`.xcf`), **Houdini/3D** (`.hda`/`.usd`/`.glb`/`.abc`), **DAW audio**, and **Tiled/LDtk** maps |
| `bolu_configure_npc_memory` | Seeds persistent `AximNPCMemory` facts/backstory for any NPC in plain English |
| `bolu_render_preview` | One-click AXIM-OS GPU preview renderer (`Metal`/`Vulkan`, zero CUDA) outputting a ready-to-view PNG |
| `bolu_launch_project` | Launches the generated project inside the AXIM-OS-gated Bolu Editor |

---

## Option 1: Connect Claude Desktop / Cursor / Windsurf / Antigravity

Copy `tools/bolu_mcp/configs/claude_desktop_config.json` (or `cursor_mcp.json`) into your MCP client config:

```json
{
  "mcpServers": {
    "bolu-axim": {
      "command": "python3",
      "args": ["/ABSOLUTE/PATH/TO/Bolu/tools/bolu_mcp/server.py"],
      "env": {
        "AXIM_LICENSE_KEY": "<YOUR_AXIM_LICENSE_KEY>"
      }
    }
  }
}
```

Then just ask your AI assistant:
> *"Create a 2D cyberpunk arena game called Neon Quest with an adaptive oracle NPC who remembers where I hide, add a plasma gem at (720, 280), and render a preview."*

---

## Option 2: Bring Any Local or Cloud Model (`byom_agent.py`)

Use `tools/bolu_mcp/byom_agent.py` to connect **any OpenAI-compatible model** (local **Ollama**, OpenAI, OpenRouter, vLLM, or AXIM-OS inference) directly to Bolu MCP with zero extra installs:

```bash
# Local Ollama (free & private)
BYOM_BASE_URL=http://localhost:11434/v1 BYOM_MODEL=qwen2.5:7b \
  python3 tools/bolu_mcp/byom_agent.py "Create a 2D arena game called Solar Drift and render a preview"

# OpenAI / OpenRouter / Custom API
BYOM_BASE_URL=https://api.openai.com/v1 BYOM_API_KEY=sk-... BYOM_MODEL=gpt-4o-mini \
  python3 tools/bolu_mcp/byom_agent.py "Build a 3D world with a merchant NPC and render it"
```

---

## Verification

Run the automated end-to-end MCP test suite (exercises all 7 tools over `stdio` and renders a live AXIM-OS GPU preview PNG):

```bash
python3 tools/bolu_mcp/test_mcp_server.py
```
