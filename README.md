<!-- markdownlint-disable MD033 MD041 -->
<p align="center">
  <img src="./imgs/w55mh32x_vscode_basic_banner.png" alt="w55mh32x_vscode_basic_banner" width="800" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/license-MIT-blue.svg" alt="License: MIT">
  <img src="https://img.shields.io/badge/MCU-W55MH32%20Cortex--M3-green.svg" alt="MCU: W55MH32 (Cortex-M3)">
  <img src="https://img.shields.io/badge/toolchain-arm--none--eabi--gcc-orange.svg" alt="Toolchain: arm-none-eabi-gcc">
</p>
<!-- markdownlint-enable MD033 MD041 -->

<p align="center">English | <a href="./README.zh.md">简体中文</a></p>

## Overview

A CMake template for **WIZnet W55MH32** firmware development on a Cortex-M3 core. The project pairs the vendor Standard Peripheral Library (SPL) with `arm-none-eabi-gcc`, Ninja, and cortex-debug so that a fresh clone can configure, build, flash, and
debug without further setup. It also includes demos for testing.

The repository is organized to keep vendor code (CMSIS, SPL drivers, DSP libraries) untouched while application code lives under `core/`.

## MCU Info

| Item | Value |
| ---- | ----- |
| Vendor | WIZnet |
| Family | W55MH32 |
| Core | ARM Cortex-M3 |
| FPU | None (soft float) |
| Toolchain | arm-none-eabi-gcc, `nano.specs` (custom syscall stubs via `core/src/syscalls.c`) |
| Build flags | `-mcpu=cortex-m3 -mthumb -mfloat-abi=soft` |

Flash and SRAM addresses, sizes, and section layout are defined in `w55mh32x_flash.ld`. Reference manuals and the datasheet are shipped under `docs/`.

## Requirements

| Tool | Required | Version | Notes |
| ---- | -- | ------- | ----- |
| `arm-none-eabi-gcc` | ✅ | 10.3+ | C11 / C++17 capable |
| CMake |✅ | 3.25+ | Required for `CMakeUserPresets.json` preset schema v6 |
| Ninja |✅ | any recent | Used by all presets |
| Visual Studio Code |  | latest | Workspace ships recommended extensions |
| pyOCD + WIZ-Link |  | optional | For .vscode flashing/debugging via Debug (pyOCD + WIZ-Link)  |
| `arm-none-eabi-gdb` / `gbd-multiarch` |  | optional | For .vscode flashing/debugging via Debug (pyOCD + WIZ-Link) |
|`JLinkCommander` | | optional | For .vscode flashing/debugging via Debug (J-Link) |

Recommended VS Code extensions are pulled in automatically from `.vscode/extensions.json` (Cortex-Debug, CMake Tools, C/C++ IntelliSense, ARM syntax, linker script highlighting).

## Prerequisites

| Tool | Version | Used for |
| --- | --- | --- |
| [CMake](https://cmake.org/download/) | ≥ 3.25 | configure / build |
| [Ninja](https://ninja-build.org/) | any | build backend |
| [Arm GNU Toolchain](https://learn.arm.com/install-guides/gcc/arm-gnu/) (`arm-none-eabi`) | any recent | compiler, objcopy, gdb |
| [pyOCD](https://pyocd.io/) | any recent | flashing / debugging (optional) |
| [JLink](https://www.segger.com/downloads/jlink/) | any recent | flashing / debugging (optional) |

> WSL/Linux is the recommended environment.

**Ubuntu / WSL (24.04+):**
```bash
sudo apt install cmake ninja-build gcc-arm-none-eabi gdb-multiarch
```
> **Older Ubuntu** apt's CMake is too old (this project needs ≥ 3.25).
>
> Install a newer one via pip / uv instead: `pip install cmake` or `uv tool install cmake`.

**Windows:**
```powershell
winget install Kitware.CMake Ninja-build.Ninja
```

> winget automatically puts applications to PATH. If other method is used, add PATH to enviroment vairables

Install the Arm GNU Toolchain from the link above and tick *"Add path to environment variable"*.

Install the JLink from the link above and choose **Use Legacy USB Driver** before installing for older SEGGER.
Also put the JLink PATH to Environment variable.

## Project Structure

```text
.
├── CMakeLists.txt              Root project + executable target (Core build files add here)
├── CMakeUserPresets.json.example  Preset template → copy to CMakeUserPresets.json
├── cmake/
│   ├── gcc-arm-none-eabi.cmake Toolchain (cortex-m3, soft FP)
│   └── w55mh32/
│       └── CMakeLists.txt      INTERFACE library bundling SPL + CMSIS
|
├── core/                       Your main application
│   ├── inc/                    Application headers (main.h, *_it.h, conf)
│   └── src/                    main.c, w55mh32_it.c, w55mh32_msp.c,
│                               syscalls.c + sysmem.c (newlib stubs),
├── lib/
│   └── w55mh32-sdk/            W55MH32-Reference-Code Repository as Library
|       ├── ModuleDemo/         Original Keil Demo code
|       └── Libraries/
|           ├── CMSIS           CMSIS system/core sources
│           ├── CORE            Cortex-M3 Lib + GCC/Keil Startup script (vector table, SystemInit)
│           ├── ioLibrary       Ethernet APIs
│           ├── JLINK_Ini       JLink
│           └── W55MH32Lib      W55MH32 Peripheral APIs
|
├── test/                       GCC Demo Test folder (Uses CMake txt with Keil Demo code)
├── tools/                      Flashing tool using pyOCD (Check ReadMe)
├── docs/                       Reference manuals + datasheet (PDF)
├── w55mh32x_flash.ld           GNU LD linker script (flash + SRAM layout)
└── .vscode/                    Team-shared tasks, launch, IntelliSense
```

## Getting Started

```bash
# 1. Clone
git clone https://github.com/wiznethk-git/w55mh32x_vscode_basic.git
cd w55mh32x_gcc_cmake

# 2. Fetch SDK submodule
git submodule update --init --recursive

# 3. Create your local presets (REQUIRED — see "Local presets" below)
cp CMakeUserPresets.json.example CMakeUserPresets.json
#    then edit ARM_TOOLCHAIN_DIR and strip the // comment lines

# 4. Configure (Debug)
cmake --preset debug

# 5. Build
cmake --build --preset debug

# Extra, to build demo
cmake --preset demo
cmake --build --preset demo --target DAC_OutAudio

# 6. Output
#    build/debug/w55mh32x_vscode_basic.elf
#    build/debug/w55mh32x_vscode_basic.hex
#    build/debug/w55mh32x_vscode_basic.bin

# 7. Flash
# To flash, either
#    1: Directly pull .hex to DAPLink, or
#    2: run pyOCD in tools, or
#    3: run Debugger in VSCode
```

Your own code should belong in *core/* folder, currently it is bundled as an HTTP server.

Swap `debug/demo`  for `release` to get an optimized build.

*Note*:
Include any extra sources under `CMakeLists.txt` for core builds.

## Local presets (required)

The build presets (`debug` / `release`) live in `CMakeUserPresets.json`, which is **gitignored** so machine-specific toolchain paths never reach the shared repo. A fresh clone has no `CMakeUserPresets.json`, so you must create one from the template before configuring — otherwise CMake reports a missing
preset:

```bash
cp CMakeUserPresets.json.example CMakeUserPresets.json
```

Then edit `CMakeUserPresets.json`:

1. Set `ARM_TOOLCHAIN_DIR` to your own `arm-none-eabi-gcc` `bin/` directory, or delete the line if the toolchain is already on your `PATH`.
1. Remove every `// ...` comment line — always strip all comments so the preset file parses cleanly.

With `cmake.useCMakePresets` enabled, the VS Code CMake Tools extension picks up `ARM_TOOLCHAIN_DIR` automatically when you select the `debug` / `release` preset.

Inside VS Code, hit `Ctrl+Shift+B` to run the default **Build (debug)** task. Additional **CMake: configure** and **Clean** tasks are available from the task list. Flashing and debugging are driven by the Cortex-Debug launch configurations in `.vscode/launch.json` (pyOCD + WIZ-Link).

> **Note:** All build presets (`debug` / `release`) live in `CMakeUserPresets.json`. A fresh clone has none, so create it first (see
> **Local presets** above) — otherwise `Ctrl+Shift+B`, the CMake Tools GUI, and `cmake --preset ...` all fail with a missing-preset error.

To switch the builds on VS code for debugger,
1) `Ctrl-Shift-P` to select `CMake: Select Configure Preset` (ensure `cmake --preset xx` has been run)
2) `Ctrl-Shift-P` to select `CMake: Select Build Preset` for the correct .elf
3) Start Debugger

## Demo Testing

Every SDK ModuleDemo is a separate CMake target. Configure once with the `demo` preset, then build any target by name:

```bash
cmake --preset demo
cmake --build --preset demo --target <target>     # e.g. --target GPIO_IOOut
```

Output goes to `build/demo/`. Full target list, network settings and how to customise a demo:
see [test/ReadMe.md](./test/ReadMe.md).

## License

[MIT License](./LICENSE)

Copyright (c) 2026 [uoohyo](https://github.com/uoohyo)<br>
Copyright (c) 2026 [wizneth-git](https://github.com/wiznethk-git)

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
