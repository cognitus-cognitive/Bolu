"""Local auto-schema database layer for Bolu Cinematic Studio.

Defaults to embedded SQLite (zero-setup for local users) and supports optional
local PostgreSQL when BOLU_DB_URL is set to postgres:// or postgresql://.
"""

from __future__ import annotations

import json
import os
import re
import sqlite3
import threading
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Optional


DEFAULT_SETTINGS: dict[str, str] = {
    "bolu_license_key": "",
    "video_engine": "bolu_cinema",
    "default_aspect_ratio": "16:9",
    "default_fps": "24",
    "db_mode": "sqlite",
}


def utc_now_iso() -> str:
    """Return an ISO-8601 UTC timestamp string."""
    return datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")


def translate_schema_for_postgres(sqlite_ddl: str) -> str:
    """Translate canonical schema.sql DDL into clean PostgreSQL-compatible DDL."""
    pg = sqlite_ddl
    pg = re.sub(
        r"\bINTEGER\s+PRIMARY\s+KEY\s+AUTOINCREMENT\b",
        "SERIAL PRIMARY KEY",
        pg,
        flags=re.IGNORECASE,
    )
    pg = re.sub(r"\bREAL\b", "DOUBLE PRECISION", pg, flags=re.IGNORECASE)
    pg = re.sub(r"\bDATETIME\b", "TIMESTAMP", pg, flags=re.IGNORECASE)
    return pg


def _convert_qmark_to_pg(sql: str) -> str:
    """Convert SQLite '?' placeholders outside quoted string literals to '%s'."""
    out: list[str] = []
    in_single = False
    i = 0
    while i < len(sql):
        ch = sql[i]
        if ch == "'":
            if in_single and i + 1 < len(sql) and sql[i + 1] == "'":
                out.append("''")
                i += 2
                continue
            in_single = not in_single
            out.append(ch)
        elif ch == "?" and not in_single:
            out.append("%s")
        else:
            out.append(ch)
        i += 1
    return "".join(out)


class Database:
    """Thread-safe local SQL database wrapper (SQLite default, optional Postgres)."""

    def __init__(self, root_dir: Path, db_url: Optional[str] = None) -> None:
        self.root_dir = Path(root_dir)
        self.data_dir = self.root_dir / "data"
        self.data_dir.mkdir(parents=True, exist_ok=True)
        self.schema_path = Path(__file__).with_name("schema.sql")
        self.lock = threading.RLock()

        raw_url = (db_url or os.environ.get("BOLU_DB_URL", "")).strip()
        if raw_url.startswith(("postgres://", "postgresql://")):
            self.backend = "postgresql"
            self.db_target = raw_url
        else:
            self.backend = "sqlite"
            if raw_url.startswith("sqlite:///"):
                self.sqlite_path = Path(raw_url[len("sqlite:///") :])
            elif raw_url:
                self.sqlite_path = Path(raw_url)
            else:
                self.sqlite_path = self.data_dir / "bolu_cinematic.db"
            self.sqlite_path.parent.mkdir(parents=True, exist_ok=True)
            self.db_target = str(self.sqlite_path)

        self._pg_mod = None
        if self.backend == "postgresql":
            self._pg_mod = self._import_pg_driver()

    @staticmethod
    def _import_pg_driver():
        for mod_name in ("psycopg", "psycopg2"):
            try:
                return __import__(mod_name)
            except ImportError:
                continue
        raise RuntimeError(
            "PostgreSQL URL configured in BOLU_DB_URL, but neither 'psycopg' nor "
            "'psycopg2' is installed. Install one or unset BOLU_DB_URL to use built-in SQLite."
        )

    def _connect(self):
        if self.backend == "sqlite":
            conn = sqlite3.connect(self.sqlite_path, check_same_thread=False)
            conn.row_factory = sqlite3.Row
            conn.execute("PRAGMA foreign_keys = ON;")
            conn.execute("PRAGMA journal_mode = WAL;")
            return conn
        return self._pg_mod.connect(self.db_target)

    def _split_statements(self, sql_text: str) -> list[str]:
        statements: list[str] = []
        buf: list[str] = []
        for line in sql_text.splitlines():
            stripped = line.strip()
            if stripped.startswith("--") or not stripped:
                continue
            buf.append(line)
            if stripped.endswith(";"):
                statements.append("\n".join(buf))
                buf = []
        if buf:
            statements.append("\n".join(buf))
        return statements

    def init_schema(self) -> dict[str, Any]:
        """Automatically create tables and seed defaults on first run."""
        schema_sql = self.schema_path.read_text(encoding="utf-8")
        if self.backend == "postgresql":
            schema_sql = translate_schema_for_postgres(schema_sql)

        with self.lock:
            conn = self._connect()
            try:
                cur = conn.cursor()
                for stmt in self._split_statements(schema_sql):
                    cur.execute(stmt)
                conn.commit()
            finally:
                conn.close()

            self._record_migration(1, "initial_bolu_cinematic_schema")
            self._seed_defaults()
            return self.get_schema_info()

    def _execute(self, sql: str, params: tuple = (), fetch: str = "none") -> Any:
        with self.lock:
            conn = self._connect()
            try:
                if self.backend == "postgresql":
                    pg_sql = _convert_qmark_to_pg(sql)
                    cur = conn.cursor()
                    cur.execute(pg_sql, params)
                    if fetch == "all":
                        cols = [d[0] for d in cur.description]
                        rows = [dict(zip(cols, r)) for r in cur.fetchall()]
                        conn.commit()
                        return rows
                    if fetch == "one":
                        cols = [d[0] for d in cur.description]
                        row = cur.fetchone()
                        conn.commit()
                        return dict(zip(cols, row)) if row else None
                    conn.commit()
                    return cur.rowcount
                else:
                    cur = conn.execute(sql, params)
                    if fetch == "all":
                        rows = [dict(r) for r in cur.fetchall()]
                        conn.commit()
                        return rows
                    if fetch == "one":
                        row = cur.fetchone()
                        conn.commit()
                        return dict(row) if row else None
                    conn.commit()
                    return cur.lastrowid if sql.lstrip().upper().startswith("INSERT") else cur.rowcount
            finally:
                conn.close()

    def _insert_returning_id(self, sql: str, params: tuple = ()) -> int:
        if self.backend == "postgresql":
            row = self._execute(sql + " RETURNING id", params, fetch="one")
            return int(row["id"])
        return int(self._execute(sql, params, fetch="none"))

    def _record_migration(self, version: int, name: str) -> None:
        existing = self._execute(
            "SELECT version FROM schema_migrations WHERE version = ?",
            (version,),
            fetch="one",
        )
        if not existing:
            self._execute(
                "INSERT INTO schema_migrations (version, name, applied_at) VALUES (?, ?, ?)",
                (version, name, utc_now_iso()),
            )

    def _seed_defaults(self) -> None:
        now = utc_now_iso()
        for k, v in DEFAULT_SETTINGS.items():
            if k == "db_mode":
                v = self.backend
            existing = self._execute("SELECT key FROM app_settings WHERE key = ?", (k,), fetch="one")
            if not existing:
                self._execute(
                    "INSERT INTO app_settings (key, value, updated_at) VALUES (?, ?, ?)",
                    (k, v, now),
                )
        projects = self.list_projects()
        if not projects:
            self.create_project(
                name="Bolu Cinema Showcase",
                description="Standalone stage for 3D Pose, Sketch-to-Video, and Sunny 24 kHz Voice.",
                aspect_ratio="16:9",
                fps=24,
            )

    def get_schema_info(self) -> dict[str, Any]:
        if self.backend == "sqlite":
            rows = self._execute(
                "SELECT name FROM sqlite_master WHERE type='table' AND name NOT LIKE 'sqlite_%' ORDER BY name",
                fetch="all",
            )
            tables = [r["name"] for r in rows]
        else:
            rows = self._execute(
                "SELECT tablename AS name FROM pg_tables WHERE schemaname='public' ORDER BY tablename",
                fetch="all",
            )
            tables = [r["name"] for r in rows]
        migrations = self._execute("SELECT version, name, applied_at FROM schema_migrations ORDER BY version", fetch="all")
        return {
            "backend": self.backend,
            "target": self.db_target if self.backend == "sqlite" else "postgresql://***",
            "tables": tables,
            "migrations": migrations,
        }

    # --- Projects ---
    def list_projects(self) -> list[dict[str, Any]]:
        return self._execute("SELECT * FROM projects ORDER BY id DESC", fetch="all")

    def get_project(self, project_id: int) -> Optional[dict[str, Any]]:
        return self._execute("SELECT * FROM projects WHERE id = ?", (project_id,), fetch="one")

    def create_project(
        self, name: str, description: str = "", aspect_ratio: str = "16:9", fps: int = 24
    ) -> dict[str, Any]:
        now = utc_now_iso()
        pid = self._insert_returning_id(
            "INSERT INTO projects (name, description, aspect_ratio, fps, created_at, updated_at) VALUES (?, ?, ?, ?, ?, ?)",
            (name, description, aspect_ratio, int(fps), now, now),
        )
        return self.get_project(pid)

    def delete_project(self, project_id: int) -> bool:
        count = self._execute("DELETE FROM projects WHERE id = ?", (project_id,))
        return bool(count)

    # --- 3D Scenes ---
    def list_scenes(self, project_id: Optional[int] = None) -> list[dict[str, Any]]:
        if project_id is not None:
            return self._execute(
                "SELECT * FROM scenes_3d WHERE project_id = ? ORDER BY updated_at DESC, id DESC",
                (project_id,),
                fetch="all",
            )
        return self._execute("SELECT * FROM scenes_3d ORDER BY updated_at DESC, id DESC", fetch="all")

    def save_scene(
        self,
        project_id: int,
        name: str,
        rig_data: Any,
        keyframes_data: Any,
        camera_data: Any,
        preview_path: str = "",
        scene_id: Optional[int] = None,
    ) -> dict[str, Any]:
        now = utc_now_iso()
        rig_json = json.dumps(rig_data)
        kf_json = json.dumps(keyframes_data)
        cam_json = json.dumps(camera_data)
        if scene_id:
            self._execute(
                "UPDATE scenes_3d SET name=?, rig_json=?, keyframes_json=?, camera_json=?, preview_path=?, updated_at=? WHERE id=?",
                (name, rig_json, kf_json, cam_json, preview_path, now, scene_id),
            )
            return self._execute("SELECT * FROM scenes_3d WHERE id = ?", (scene_id,), fetch="one")
        sid = self._insert_returning_id(
            "INSERT INTO scenes_3d (project_id, name, rig_json, keyframes_json, camera_json, preview_path, created_at, updated_at) VALUES (?, ?, ?, ?, ?, ?, ?, ?)",
            (project_id, name, rig_json, kf_json, cam_json, preview_path, now, now),
        )
        return self._execute("SELECT * FROM scenes_3d WHERE id = ?", (sid,), fetch="one")

    # --- Sketches ---
    def list_sketches(self, project_id: Optional[int] = None) -> list[dict[str, Any]]:
        if project_id is not None:
            return self._execute(
                "SELECT * FROM sketches WHERE project_id = ? ORDER BY id DESC",
                (project_id,),
                fetch="all",
            )
        return self._execute("SELECT * FROM sketches ORDER BY id DESC", fetch="all")

    def save_sketch(
        self,
        project_id: int,
        name: str,
        frame_paths: list[str],
        thumbnail_path: str,
        width: int = 1280,
        height: int = 720,
    ) -> dict[str, Any]:
        now = utc_now_iso()
        sid = self._insert_returning_id(
            "INSERT INTO sketches (project_id, name, frames_json, thumbnail_path, width, height, created_at) VALUES (?, ?, ?, ?, ?, ?, ?)",
            (project_id, name, json.dumps(frame_paths), thumbnail_path, int(width), int(height), now),
        )
        return self._execute("SELECT * FROM sketches WHERE id = ?", (sid,), fetch="one")

    # --- Voice Tracks ---
    def list_voices(self, project_id: Optional[int] = None) -> list[dict[str, Any]]:
        if project_id is not None:
            return self._execute(
                "SELECT * FROM voice_tracks WHERE project_id = ? ORDER BY id DESC",
                (project_id,),
                fetch="all",
            )
        return self._execute("SELECT * FROM voice_tracks ORDER BY id DESC", fetch="all")

    def get_voice(self, voice_id: int) -> Optional[dict[str, Any]]:
        return self._execute("SELECT * FROM voice_tracks WHERE id = ?", (voice_id,), fetch="one")

    def save_voice(
        self,
        project_id: int,
        name: str,
        source: str,
        file_path: str,
        transcript: str = "",
        voice_profile: str = "sunny_default",
        sample_rate: int = 24000,
        duration_sec: float = 0.0,
    ) -> dict[str, Any]:
        now = utc_now_iso()
        vid = self._insert_returning_id(
            "INSERT INTO voice_tracks (project_id, name, source, transcript, voice_profile, sample_rate, duration_sec, file_path, created_at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)",
            (project_id, name, source, transcript, voice_profile, int(sample_rate), float(duration_sec), file_path, now),
        )
        return self.get_voice(vid)

    def delete_voice(self, voice_id: int) -> bool:
        count = self._execute("DELETE FROM voice_tracks WHERE id = ?", (voice_id,))
        return bool(count)

    # --- Generation Jobs ---
    def list_jobs(self, project_id: Optional[int] = None) -> list[dict[str, Any]]:
        if project_id is not None:
            return self._execute(
                "SELECT * FROM generation_jobs WHERE project_id = ? ORDER BY id DESC",
                (project_id,),
                fetch="all",
            )
        return self._execute("SELECT * FROM generation_jobs ORDER BY id DESC", fetch="all")

    def get_job(self, job_id: int) -> Optional[dict[str, Any]]:
        return self._execute("SELECT * FROM generation_jobs WHERE id = ?", (job_id,), fetch="one")

    def create_job(
        self,
        project_id: int,
        input_kind: str,
        prompt: str,
        video_engine: str,
        aspect_ratio: str,
        duration_sec: float,
        fps: int,
        source_frames: list[str],
        voice_track_id: Optional[int] = None,
    ) -> dict[str, Any]:
        now = utc_now_iso()
        jid = self._insert_returning_id(
            """INSERT INTO generation_jobs
            (project_id, input_kind, prompt, directed_prompt, video_engine, render_backend,
             aspect_ratio, duration_sec, fps, source_frames_json, voice_track_id,
             status, progress, status_message, created_at, updated_at)
            VALUES (?, ?, ?, '', ?, 'pending', ?, ?, ?, ?, ?, 'queued', 0, 'Queued for Sunny & Video Engine', ?, ?)""",
            (
                project_id,
                input_kind,
                prompt,
                video_engine,
                aspect_ratio,
                float(duration_sec),
                int(fps),
                json.dumps(source_frames),
                voice_track_id,
                now,
                now,
            ),
        )
        return self.get_job(jid)

    def update_job(self, job_id: int, **fields: Any) -> Optional[dict[str, Any]]:
        allowed_cols = {
            "directed_prompt",
            "render_backend",
            "duration_sec",
            "status",
            "progress",
            "status_message",
            "output_video_path",
            "thumbnail_path",
            "error_message",
        }
        clean_fields = {k: v for k, v in fields.items() if k in allowed_cols}
        if not clean_fields:
            return self.get_job(job_id)
        clean_fields["updated_at"] = utc_now_iso()
        assignments = ", ".join(f"{k} = ?" for k in clean_fields)
        values = tuple(clean_fields.values()) + (job_id,)
        self._execute(f"UPDATE generation_jobs SET {assignments} WHERE id = ?", values)
        return self.get_job(job_id)

    def delete_job(self, job_id: int) -> bool:
        count = self._execute("DELETE FROM generation_jobs WHERE id = ?", (job_id,))
        return bool(count)

    # --- Settings ---
    def get_settings(self) -> dict[str, str]:
        rows = self._execute("SELECT key, value FROM app_settings", fetch="all")
        result = dict(DEFAULT_SETTINGS)
        for r in rows:
            result[r["key"]] = r["value"]
        result["db_mode"] = self.backend
        return result

    def update_settings(self, updates: dict[str, Any]) -> dict[str, str]:
        now = utc_now_iso()
        for k, v in updates.items():
            if k == "db_mode":
                continue
            val_str = str(v)
            existing = self._execute("SELECT key FROM app_settings WHERE key = ?", (k,), fetch="one")
            if existing:
                self._execute("UPDATE app_settings SET value = ?, updated_at = ? WHERE key = ?", (val_str, now, k))
            else:
                self._execute("INSERT INTO app_settings (key, value, updated_at) VALUES (?, ?, ?)", (k, val_str, now))
        return self.get_settings()
