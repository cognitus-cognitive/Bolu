#!/usr/bin/env python3
"""
Build an obfuscated, zero-source-code PyPI wheel (.whl ONLY, no sdist) for Bolu Engine.
Supports macOS, Windows, and Linux. Fails loudly if ANY .py / .c / .env file enters the wheel.
"""

from __future__ import annotations

import os
import re
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

PKG_DIR = Path(__file__).resolve().parent
REPO_ROOT = PKG_DIR.parent.parent
CINE_DIR = REPO_ROOT / "tools" / "bolu_cinematic"
SRC_PKG = PKG_DIR / "src" / "bolu_engine"
DIST_DIR = PKG_DIR / "dist"


def _minify_js(text: str) -> str:
    # Strip block comments and full-line // comments + collapse blank lines (safe for URLs/strings)
    text = re.sub(r"/\*[\s\S]*?\*/", "", text)
    lines = []
    for line in text.splitlines():
        s = line.strip()
        if not s or s.startswith("//"):
            continue
        lines.append(s)
    return "\n".join(lines)


def _minify_css(text: str) -> str:
    text = re.sub(r"/\*[\s\S]*?\*/", "", text)
    text = re.sub(r"\s+", " ", text)
    return text.strip()


def _find_engine_binary() -> Path | None:
    env_bin = os.environ.get("BOLU_ENGINE_BINARY", "").strip()
    if env_bin and Path(env_bin).exists():
        return Path(env_bin)
    bin_dir = REPO_ROOT / "bin"
    if not bin_dir.exists():
        return None
    patterns = (
        ["bolu.windows.editor.*.exe", "bolu*.exe"]
        if os.name == "nt"
        else (
            ["bolu.macos.editor.arm64", "bolu.macos.editor.*"]
            if sys.platform == "darwin"
            else ["bolu.linuxbsd.editor.*", "bolu.linux.*"]
        )
    )
    for pat in patterns:
        matches = sorted(bin_dir.glob(pat))
        if matches:
            return matches[0]
    return None


def stage_sources() -> None:
    # Clean previous staging artifacts
    for d in (SRC_PKG / "backend", SRC_PKG / "assets", SRC_PKG / "bin", PKG_DIR / "build", DIST_DIR):
        if d.exists():
            shutil.rmtree(d)

    # 1. Stage Python modules for Cython compilation (they will NOT be shipped as .py!)
    shutil.copy2(CINE_DIR / "bolu_engine_bridge.py", SRC_PKG / "_bridge.py")
    shutil.copy2(CINE_DIR / "run.py", SRC_PKG / "_studio_runner.py")

    backend_dst = SRC_PKG / "backend"
    shutil.copytree(
        CINE_DIR / "backend",
        backend_dst,
        ignore=shutil.ignore_patterns("__pycache__", "*.pyc", ".env*", "*.db", "*.sqlite*"),
    )
    # Move schema.sql to assets (not .py)
    assets_dst = SRC_PKG / "assets"
    assets_dst.mkdir(parents=True, exist_ok=True)
    if (backend_dst / "schema.sql").exists():
        shutil.move(str(backend_dst / "schema.sql"), str(assets_dst / "schema.sql"))

    # 2. Stage & minify frontend assets + brand logos
    for logo in ("cognitus_logo.png", "bolu_logo.svg"):
        lp = CINE_DIR / logo
        if lp.exists():
            shutil.copy2(lp, assets_dst / logo)

    fe_src = CINE_DIR / "frontend"
    fe_dst = assets_dst / "frontend"
    if fe_src.exists():
        for f in fe_src.rglob("*"):
            if f.is_dir() or f.name.startswith("."):
                continue
            rel = f.relative_to(fe_src)
            out = fe_dst / rel
            out.parent.mkdir(parents=True, exist_ok=True)
            if f.suffix == ".js":
                out.write_text(_minify_js(f.read_text(encoding="utf-8", errors="replace")), encoding="utf-8")
            elif f.suffix == ".css":
                out.write_text(_minify_css(f.read_text(encoding="utf-8", errors="replace")), encoding="utf-8")
            else:
                shutil.copy2(f, out)

    # 3. Stage & strip native Bolu Engine binary
    exe_src = _find_engine_binary()
    if exe_src is None:
        raise FileNotFoundError("Could not find compiled Bolu native binary in bin/. Compile with SCons first.")
    bin_dst = SRC_PKG / "bin"
    bin_dst.mkdir(parents=True, exist_ok=True)
    exe_name = "bolu.exe" if os.name == "nt" else "bolu"
    exe_out = bin_dst / exe_name
    shutil.copy2(exe_src, exe_out)
    if os.name != "nt":
        os.chmod(exe_out, 0o755)
        strip_cmd = ["strip", "-x", str(exe_out)] if sys.platform == "darwin" else ["strip", "--strip-all", str(exe_out)]
        subprocess.run(strip_cmd, check=False)
    print(f"[STAGE] Native binary staged & stripped: {exe_out} ({exe_out.stat().st_size / (1024*1024):.1f} MB)")


def build_wheel_only() -> Path:
    cmd = [sys.executable, "-m", "build", "--wheel", "--no-isolation", str(PKG_DIR)]
    subprocess.check_call(cmd, cwd=str(PKG_DIR))
    wheels = sorted(DIST_DIR.glob("*.whl"))
    if not wheels:
        raise RuntimeError("No .whl file was produced!")
    return wheels[0]


def audit_wheel_zero_source(whl_path: Path) -> None:
    forbidden_exts = {".py", ".pyc", ".pyo", ".c", ".cpp", ".cc", ".h", ".hpp", ".pyx", ".pxd", ".env"}
    bad_files: list[str] = []
    native_exts: list[str] = []
    has_engine_bin = False

    with zipfile.ZipFile(whl_path, "r") as zf:
        names = zf.namelist()
        for name in names:
            low = name.lower()
            ext = Path(low).suffix
            if ext in forbidden_exts or ".env" in Path(low).name or ".dev.vars" in low or ".wrangler" in low:
                bad_files.append(name)
            if ext in (".so", ".pyd"):
                native_exts.append(name)
            if name in ("bolu_engine/bin/bolu", "bolu_engine/bin/bolu.exe"):
                has_engine_bin = True

    size_mb = whl_path.stat().st_size / (1024 * 1024)
    print(f"[AUDIT] Wheel: {whl_path.name} ({size_mb:.2f} MB)")
    print(f"[AUDIT] Compiled native Python extensions (.so/.pyd): {len(native_exts)}")
    print(f"[AUDIT] Stripped native Bolu engine binary present: {has_engine_bin}")
    print(f"[AUDIT] Forbidden source/secret files (.py/.c/.env): {len(bad_files)}")

    if bad_files:
        for bf in bad_files[:20]:
            print(f"  [FORBIDDEN] {bf}")
        raise SystemExit("FAIL: Wheel contains exposed source or secret files!")
    if len(native_exts) < 5:
        raise SystemExit("FAIL: Expected compiled Cython native extensions inside wheel!")
    if not has_engine_bin:
        raise SystemExit("FAIL: Native Bolu engine binary missing from wheel!")
    print("[AUDIT] PASS — ZERO source code files exposed in PyPI wheel!")


def cleanup_staged_sources() -> None:
    # Remove temporary staged copies from src/bolu_engine/ (keep __init__.py and launcher.py only)
    for p in (SRC_PKG / "_bridge.py", SRC_PKG / "_studio_runner.py"):
        if p.exists():
            p.unlink()
    for d in (SRC_PKG / "backend", SRC_PKG / "assets", SRC_PKG / "bin", PKG_DIR / "build"):
        if d.exists():
            shutil.rmtree(d)
    for c_file in SRC_PKG.rglob("*.c"):
        c_file.unlink()


def main() -> int:
    try:
        stage_sources()
        whl = build_wheel_only()
        audit_wheel_zero_source(whl)
    finally:
        cleanup_staged_sources()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
