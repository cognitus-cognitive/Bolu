-- Bolu Cinematic Studio — Canonical Auto-Migrating Schema
-- Compatible with embedded SQLite (default) and local PostgreSQL (via translate_schema_for_postgres).

CREATE TABLE IF NOT EXISTS schema_migrations (
    version INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    applied_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS projects (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL,
    description TEXT NOT NULL DEFAULT '',
    aspect_ratio TEXT NOT NULL DEFAULT '16:9',
    fps INTEGER NOT NULL DEFAULT 24,
    created_at TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS scenes_3d (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id INTEGER NOT NULL REFERENCES projects(id) ON DELETE CASCADE,
    name TEXT NOT NULL,
    rig_json TEXT NOT NULL,
    keyframes_json TEXT NOT NULL,
    camera_json TEXT NOT NULL,
    preview_path TEXT NOT NULL DEFAULT '',
    created_at TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS sketches (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id INTEGER NOT NULL REFERENCES projects(id) ON DELETE CASCADE,
    name TEXT NOT NULL,
    frames_json TEXT NOT NULL,
    thumbnail_path TEXT NOT NULL DEFAULT '',
    width INTEGER NOT NULL DEFAULT 1280,
    height INTEGER NOT NULL DEFAULT 720,
    created_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS voice_tracks (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id INTEGER NOT NULL REFERENCES projects(id) ON DELETE CASCADE,
    name TEXT NOT NULL,
    source TEXT NOT NULL,
    transcript TEXT NOT NULL DEFAULT '',
    voice_profile TEXT NOT NULL DEFAULT 'sunny_default',
    sample_rate INTEGER NOT NULL DEFAULT 24000,
    duration_sec REAL NOT NULL DEFAULT 0.0,
    file_path TEXT NOT NULL,
    created_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS generation_jobs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_id INTEGER NOT NULL REFERENCES projects(id) ON DELETE CASCADE,
    input_kind TEXT NOT NULL,
    prompt TEXT NOT NULL,
    directed_prompt TEXT NOT NULL DEFAULT '',
    video_engine TEXT NOT NULL DEFAULT 'hunyuan_1_5_fp8',
    render_backend TEXT NOT NULL DEFAULT 'local_preview',
    aspect_ratio TEXT NOT NULL DEFAULT '16:9',
    duration_sec REAL NOT NULL DEFAULT 4.0,
    fps INTEGER NOT NULL DEFAULT 24,
    source_frames_json TEXT NOT NULL DEFAULT '[]',
    voice_track_id INTEGER REFERENCES voice_tracks(id) ON DELETE SET NULL,
    status TEXT NOT NULL DEFAULT 'queued',
    progress INTEGER NOT NULL DEFAULT 0,
    status_message TEXT NOT NULL DEFAULT 'Queued',
    output_video_path TEXT NOT NULL DEFAULT '',
    thumbnail_path TEXT NOT NULL DEFAULT '',
    error_message TEXT NOT NULL DEFAULT '',
    created_at TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS app_settings (
    key TEXT PRIMARY KEY,
    value TEXT NOT NULL,
    updated_at TEXT NOT NULL
);
