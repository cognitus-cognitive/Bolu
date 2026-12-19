import os
import subprocess
import sys
from pathlib import Path


def _find_native_binary(pkg_dir: Path) -> Path:
    bin_dir = pkg_dir / "bin"
    candidates = ["bolu.exe", "bolu"] if os.name == "nt" else ["bolu", "bolu.macos.editor.arm64", "bolu.linuxbsd.editor.x86_64"]
    for name in candidates:
        p = bin_dir / name
        if p.exists():
            return p
    raise FileNotFoundError(f"Bolu native engine binary not found in {bin_dir}")


def main() -> int:
    pkg_dir = Path(__file__).resolve().parent
    exe = _find_native_binary(pkg_dir)
    if os.name != "nt":
        try:
            os.chmod(exe, os.stat(exe).st_mode | 0o111)
        except OSError:
            pass

    env = os.environ.copy()
    env.setdefault("BOLU_ASSETS_DIR", str(pkg_dir / "assets"))
    env.setdefault("BOLU_BRIDGE_MODULE", "bolu_engine._bridge")
    env.setdefault("BOLU_PYTHON_EXE", sys.executable)

    args = sys.argv[1:] if len(sys.argv) > 1 else ["--project-manager"]
    if os.name == "nt":
        return subprocess.call([str(exe), *args], env=env)
    os.execve(str(exe), [str(exe), *args], env)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
