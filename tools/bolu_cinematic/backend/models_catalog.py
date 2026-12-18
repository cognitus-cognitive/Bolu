"""Creator-Facing Bolu Style & Model Catalog."""

from __future__ import annotations

from typing import Any


MODEL_CATALOG: list[dict[str, Any]] = [
    {
        "id": "bolu/cinema",
        "name": "Bolu Cinema",
        "author": "Bolu Cloud",
        "task_type": "AI Video & Cinema",
        "provider": "Bolu Cloud",
        "badge_color": "#d49442",
        "initials": "BC",
        "description": "Flagship photorealistic human cinema generation with automated camera motion & lighting.",
        "capabilities": ["Photorealistic Human", "3D Pose & Sketch", "Bolu Cloud"],
        "target_slot": "video_engine",
        "engine_id": "bolu_cinema",
    },
    {
        "id": "bolu/sketch-to-cinema",
        "name": "Bolu Sketch-to-Cinema",
        "author": "Bolu Cloud",
        "task_type": "Sketch / Pose to Video",
        "provider": "Bolu Cloud",
        "badge_color": "#e3a756",
        "initials": "BS",
        "description": "Transforms your rough 2D sketch or 3D character pose directly into photorealistic cinema footage.",
        "capabilities": ["Sketch-to-Photo", "3D Pose Guided", "Bolu Cloud"],
        "target_slot": "video_engine",
        "engine_id": "bolu_sketch_cinema",
    },
    {
        "id": "bolu/cinema-hd",
        "name": "Bolu Cinema High Detail",
        "author": "Bolu Cloud",
        "task_type": "AI Video & Cinema",
        "provider": "Bolu Cloud",
        "badge_color": "#3d7bc9",
        "initials": "HD",
        "description": "Studio-grade atmospheric lighting and rich cinematic color fidelity.",
        "capabilities": ["High Detail", "Dramatic Lighting", "Bolu Cloud"],
        "target_slot": "video_engine",
        "engine_id": "bolu_cinema_hd",
    },
    {
        "id": "bolu/sunny-voice",
        "name": "Bolu Sunny Voice (24 kHz)",
        "author": "Bolu Voice Studio",
        "task_type": "Voice & Dialogue",
        "provider": "Bolu Built-in",
        "badge_color": "#38a169",
        "initials": "BV",
        "description": "Expressive 24 kHz neural human voices (Ava, Andrew, Emma, Brian, Sonia, Ezinne, Abeo) + mic recording.",
        "capabilities": ["24 kHz Voice", "7 Human Voices", "Included"],
        "target_slot": "voice",
        "voice_profile": "sunny_warm",
    },
    {
        "id": "bolu/storyboard-previz",
        "name": "Storyboard Previz (Offline)",
        "author": "Bolu Engine",
        "task_type": "Manual Animatic",
        "provider": "Bolu Offline",
        "badge_color": "#64748b",
        "initials": "PV",
        "description": "Instant offline animatic & camera dolly preview from your 2D sketch or 3D pose keyframes (No AI).",
        "capabilities": ["No AI", "Offline", "Instant Animatic"],
        "target_slot": "video_engine",
        "engine_id": "storyboard_previz",
    },
]
