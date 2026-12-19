import os
import shutil
import subprocess
import sys
from pathlib import Path

from Cython.Build import cythonize
from setuptools import Extension, setup
from setuptools.command.build_ext import build_ext
from setuptools.command.build_py import build_py

ROOT = Path(__file__).resolve().parent
SRC_ROOT = ROOT / "src"
PKG_ROOT = SRC_ROOT / "bolu_engine"


def _discover_extensions() -> list[Extension]:
    exts: list[Extension] = []
    extra_compile = ["/O2"] if os.name == "nt" else ["-O3", "-fvisibility=hidden"]
    extra_link = [] if os.name == "nt" else (["-Wl,-x"] if sys.platform == "darwin" else ["-Wl,--strip-all"])

    for py_file in sorted(PKG_ROOT.rglob("*.py")):
        rel = py_file.relative_to(SRC_ROOT)
        mod_name = ".".join(rel.with_suffix("").parts)
        exts.append(
            Extension(
                name=mod_name,
                sources=[str(py_file.relative_to(ROOT))],
                extra_compile_args=extra_compile,
                extra_link_args=extra_link,
            )
        )
    return exts


def _discover_package_data() -> list[str]:
    files: list[str] = []
    for sub in ("bin", "assets"):
        d = PKG_ROOT / sub
        if not d.exists():
            continue
        for f in sorted(d.rglob("*")):
            if f.is_file() and f.suffix not in (".py", ".pyc", ".c", ".cpp", ".h", ".env"):
                files.append(str(f.relative_to(PKG_ROOT)))
    return files


class ZeroSourceBuildPy(build_py):
    """Strip ALL .py source files from the built wheel — only compiled native binaries ship."""

    def find_package_modules(self, package, package_dir):
        return []

    def build_module(self, module, module_file, package):
        return None


class StrippedBuildExt(build_ext):
    """Strip symbols from compiled native extensions and remove generated .c files."""

    def run(self):
        super().run()
        # Strip compiled .so binaries on macOS / Linux
        if os.name != "nt":
            strip_cmd = ["strip", "-x"] if sys.platform == "darwin" else ["strip", "--strip-unneeded"]
            for ext_path in Path(self.build_lib).rglob("*.so"):
                subprocess.run([*strip_cmd, str(ext_path)], check=False)
        # Clean up generated Cython .c files from source tree
        for c_file in PKG_ROOT.rglob("*.c"):
            try:
                c_file.unlink()
            except OSError:
                pass


import Cython.Compiler.Options as cython_options
cython_options.docstrings = False

ext_modules = cythonize(
    _discover_extensions(),
    compiler_directives={
        "language_level": "3",
        "embedsignature": False,
        "binding": False,
        "linetrace": False,
        "emit_code_comments": False,
    },
    nthreads=os.cpu_count() or 4,
    quiet=True,
)

readme = (ROOT / "README.md").read_text(encoding="utf-8") if (ROOT / "README.md").exists() else ""

setup(
    name="bolu-engine",
    version="0.0.1",
    description="Bolu Engine v0.0.1 — Commercial 2D & 3D Game Creation and Cinematic AI Studio by Cognitus Lab",
    long_description=readme,
    long_description_content_type="text/markdown",
    author="Cognitus Lab",
    url="https://cognitus.grrn.io",
    project_urls={
        "Homepage": "https://cognitus.grrn.io",
        "Terms of Use": "https://cognitus.grrn.io/terms-of-use",
        "Terms and Conditions": "https://cognitus.grrn.io/terms-and-conditions",
        "Privacy Policy": "https://cognitus.grrn.io/privacy-policy",
        "Disclaimer": "https://cognitus.grrn.io/disclaimer",
    },
    license="Proprietary",
    classifiers=[
        "Development Status :: 4 - Beta",
        "License :: Other/Proprietary License",
        "Operating System :: MacOS :: MacOS X",
        "Operating System :: Microsoft :: Windows",
        "Operating System :: POSIX :: Linux",
        "Programming Language :: Python :: 3",
        "Topic :: Multimedia :: Graphics :: 3D Modeling",
        "Topic :: Multimedia :: Video",
    ],
    python_requires=">=3.10",
    install_requires=["axim-os"],
    package_dir={"": "src"},
    packages=["bolu_engine", "bolu_engine.backend", "bolu_engine.backend.engines"],
    package_data={"bolu_engine": _discover_package_data()},
    include_package_data=False,
    ext_modules=ext_modules,
    cmdclass={"build_py": ZeroSourceBuildPy, "build_ext": StrippedBuildExt},
    entry_points={
        "console_scripts": [
            "bolu=bolu_engine.launcher:main",
        ],
    },
    zip_safe=False,
)
