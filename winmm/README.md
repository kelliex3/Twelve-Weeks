# winmm: client source

This folder holds the C++ source of the multiplayer client for The Last of Us Part II Remastered on PC.
It builds as `winmm.dll`. The game loads that file as its winmm proxy, and the same file also holds the mod code.

## How the shipped winmm.dll is made

The shipped `winmm.dll` is built from this folder with `tools/winmm_abi/build_winmm.py`. See the Client section
of [CONTRIBUTING.md](../CONTRIBUTING.md): it lists what the build needs and where the movement and animation sync
code lives.

## Two game exes

Steam ships two builds of the game: `tlou-ii.exe` (AVX2) and `tlou-ii-l.exe` (no AVX2, started on older CPUs).
They hold the same code at other addresses. The same `winmm.dll` runs on both:

- every exe RVA in `src` is a `tlou-ii.exe` one written as `T2R_RVA(0x...)` (`src/loader/exe-build.hpp`). On
  `tlou-ii-l.exe` the loader looks it up in `src/loader/exe-l-map.inc`;
- `tools/winmm_abi/exe_l_rva.py` writes that file from `tools/winmm_abi/exe_l_rva.tsv`. It fails when an RVA has no
  row, or when a hex literal that looks like an exe address is not wrapped. Run it after adding a hook;
- scan patterns (`src/engine/patterns.hpp`) wildcard the bytes that differ. Check them on both exes with
  `tools/winmm_abi/exe_l_pattern_probe.py --game <game folder>`.

## What is not here

- `psarc/`, `widgets/`, `music/`: data taken from the game (archive contents, UI widgets, menu music).
- Decompiler output and `local-config.cmake` (machine-local).

The archive keystream key, nonce and verify key in `CMakeLists.txt` are zero. Set your own with
`-DTO1_PSARC_KEY=... -DTO1_PSARC_NONCE=... -DTO1_VERIFY_KEY=...`.

## Building

Requirements:

- Windows, CMake 3.25 or later, Python 3.
- Visual Studio 2022 or 2026 with the "C++ Clang tools for Windows" component. Or an LLVM toolchain on PATH:
  `clang-cl`, `lld-link`, `llvm-rc`, `llvm-ml`, `llvm-lib`, `llvm-strip`.
- `gui2.exe` (widget baker) and `ndarc.exe` (archive packer) on PATH.
- Your own `psarc/` and `widgets/` folders next to `CMakeLists.txt`. The configure step stops when they are empty.

Steps:

1. Copy `local-config.cmake.example` to `local-config.cmake` and set your game folders.
2. Configure and build:

```bat
cmake --preset ninja-release
cmake --build --preset ninja-release
```

Or use the Visual Studio presets (`vs2022`, `to1-release`). `TO1Debug` adds logging and the NET debug menu (F1).
The build fetches safetyhook (with Zydis) from GitHub.
