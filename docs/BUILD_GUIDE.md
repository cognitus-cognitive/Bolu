# Bolu Engine Build & Export Guide

## Prerequisites
- **Python 3.10+** & **SCons 4.x** (`pip install scons`)
- **Rust toolchain** (`cargo` + `rustc` 1.70+)
- **C++17 compiler** (Clang on macOS, GCC/Clang on Linux, MSVC on Windows)
- **AXIM-OS** installed & activated (`pip install axim-os && python3 -m axim auth activate <KEY>`)

## Building the Rust AXIM-OS Gate
SCons invokes Cargo automatically if `libbolu_axim_gate.a` is missing, or you can build and test it directly:
```bash
cd modules/axim_os/rust_gate
cargo test
MACOSX_DEPLOYMENT_TARGET=11.0 cargo build --release
```

## Building the Bolu Editor

### macOS (Apple Silicon)
```bash
python3 -m SCons platform=macos target=editor vulkan=no metal=no accesskit=no angle=no debug_symbols=no -j$(sysctl -n hw.ncpu)
# Output: bin/bolu.macos.editor.arm64
```
*(With full Xcode + Vulkan SDK / MoltenVK installed, omit `vulkan=no metal=no` to enable native RD Metal/Vulkan drivers.)*

### Linux (Vulkan SPIR-V)
```bash
python3 -m SCons platform=linuxbsd target=editor -j$(nproc)
# Output: bin/bolu.linuxbsd.editor.x86_64
```

### Windows
```bash
python -m SCons platform=windows target=editor -j%NUMBER_OF_PROCESSORS%
# Output: bin/bolu.windows.editor.x86_64.exe
```

## Building AXIM-Gated Export Templates
Exported games link the exact same `libbolu_axim_gate.a` inside `Main::setup()`, guaranteeing AXIM-OS exclusivity in shipped builds:
```bash
python3 -m SCons platform=macos target=template_release -j$(sysctl -n hw.ncpu)
python3 -m SCons platform=linuxbsd target=template_release -j$(nproc)
```
