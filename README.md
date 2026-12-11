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
| pyOCD + WIZ-Link |  | optional | For flashing/debugging (via `.vscode/launch.json`) |
| `arm-none-eabi-gdb` / `gbd-multiarch1` |  | optional |  For flashing/debugging (via `.vscode/launch.json`) |

Recommended VS Code extensions are pulled in automatically from `.vscode/extensions.json` (Cortex-Debug, CMake Tools, C/C++ IntelliSense, ARM syntax, linker script highlighting).

## Prerequisites

| Tool | Version | Used for |
| --- | --- | --- |
| [CMake](https://cmake.org/download/) | ≥ 3.25 | configure / build |
| [Ninja](https://ninja-build.org/) | any | build backend |
| [Arm GNU Toolchain](https://learn.arm.com/install-guides/gcc/arm-gnu/) (`arm-none-eabi`) | any recent | compiler, objcopy, gdb |
| [pyOCD](https://pyocd.io/) | any recent | flashing / debugging (optional) |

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
Install the Arm GNU Toolchain from the link above and tick *"Add path to environment variable"*.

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
cd w55mh32x_vscode_basic

# 2. Create your local presets (REQUIRED — see "Local presets" below)
cp CMakeUserPresets.json.example CMakeUserPresets.json
#    then edit ARM_TOOLCHAIN_DIR and strip the // comment lines

# 3. Configure (Debug)
cmake --preset debug

# 4. Build
cmake --build --preset debug

# Extra, to build demo
cmake --preset demo
cmake --build --preset demo --target DAC_OutAudio

# 5. Output
#    build/debug/w55mh32x_vscode_basic.elf
#    build/debug/w55mh32x_vscode_basic.hex
#    build/debug/w55mh32x_vscode_basic.bin

# 6. Flash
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

## Demo Testing

Every SDK ModuleDemo is a separate CMake target. Configure once with the `demo` preset, then build any target by name:

```bash
cmake --preset demo
cmake --build --preset demo --target <target>     # e.g. --target GPIO_IOOut
```

Output (`.elf`, `.hex`, `.bin`, `.map`) is written to `build/demo/`.

### Peripheral demos

| Group | `--target` values |
| --- | --- |
| ADC | `ADC_AnalogWatchdog` `ADC_Double` `ADC_Single` `ADC_VrefintTemper` |
| BKP | `BKP_BackupData` `BKP_Tamper` |
| CAN | `CAN_LoopBack` `CAN_Normal` |
| CRC | `CRC_DifferentCrcMode` |
| CRYPT | `CRYPT` |
| DAC | `DAC_OutAudio` `DAC_OutDMASineWave` `DAC_OutNoiseWave` `DAC_OutTriangleWave` |
| FLASH | `FLASH` |
| GPIO | `GPIO_IOInput` `GPIO_IOInput_Sram` `GPIO_IOOut` |
| IAP | `IAP_Bootloader` `APP_Test` |
| IIC | `IIC_IntTransmit` `IIC_Software` |
| IIS | `IIS_CS4344` `IIS_Dma` `IIS_Int` |
| IWDG | `IWDG_Reset` |
| MCO | `MCO_PllDiv` |
| MPU | `MPU_Test` |
| OTP | `OTP_WriteRead` |
| PWR | `PWR_PVD` `PWR_Standby` `PWR_Stop` |
| RCC | `RCC_HSIConfig` `RCC_HighFrequencyConfig` |
| RTC | `RTC_Calendar` `RTC_LSICalib` |
| SDIO | `SDIO_SDCardFatfs` |
| SPI | `SPI_DMA` `SPI_Flash` `SPI_MasterSlaveDma` |
| TIM | `TIM_Basic` `TIM_CalibrationLsi` `TIM_InputCapture` `TIM_OutPwm` `TIM_Tim9` `TIM_Touch` |
| TRNG | `TRNG_IntTest` `TRNG_PollingTest` |
| USART | `USART_Asyn` `USART_Irda` `USART_LIN` `USART_Rs485` `USART_SmartCard` |
| WWDG | `WWDG_Int` `WWDG_Reset` |

### WZTOE (Ethernet) demos

| # | `--target` | | # | `--target` |
| --- | --- | --- | --- | --- |
| 01 | `WZTOE_01_Network_Install` | | 19 | `WZTOE_19_FTP_Client` |
| 02 | `WZTOE_02_DHCP` | | 20 | `WZTOE_20_WOL` |
| 03 | `WZTOE_03_TCP_Client` | | 21 | `WZTOE_21_PHY_Mode_Config` |
| 04 | `WZTOE_04_TCP_Server` | | 22 | `WZTOE_22_MQTT_Aliyun` |
| 05 | `WZTOE_05_UDP` | | 23 | `WZTOE_23_MQTT_S_OneNET` |
| 06 | `WZTOE_06_UDP_Multicast` | | 24 | `WZTOE_24_TCP_Client_Multi_Socket` |
| 07 | `WZTOE_07_DNS` | | 25 | `WZTOE_25_TCP_Server_Multi_Socket` |
| 08 | `WZTOE_08_HTTP_Client` | | 26 | `WZTOE_26_OTA_BOOT` + `WZTOE_26_OTA_APP` ¹ |
| 09 | `WZTOE_09_HTTP_Server` | | 27 | `WZTOE_27_interrupt` |
| 10 | `WZTOE_10_SNTP` | | 28 | `WZTOE_28_Ethernet_Rate_Test` |
| 11 | `WZTOE_11_SMTP` | | 29 | `WZTOE_29_Modbus_TCP_Server` |
| 12 | `WZTOE_12_NetBIOS` | | 30 | `WZTOE_30_HTTP_Server_NetBIOS` |
| 13 | `WZTOE_13_UPnP` | | 31 | `WZTOE_31_Factory_Firmware` |
| 14 | `WZTOE_14_TFTP` | | 32 | `WZTOE_32_TLS` |
| 15 | `WZTOE_15_SNMP` | | 33 | `WZTOE_33_MQTTS_adafruit_io` |
| 16 | `WZTOE_16_PING` | | 34 | `WZTOE_34_RTTHREAD_TCP` ² |
| 17 | `WZTOE_17_ARP` | | 35 | `WZTOE_35_RTTHREAD_UDP` ² |
| 18 | `WZTOE_18_FTP_Server` | | | |

¹ Bootloader (`0x08000000`) + application (`0x08010000`); flash BOOT first, then upload APP over the network (UDP 1460 / TCP 30000 OTA protocol).<br>
² Runs on RT-Thread Nano (own startup file and linker script under `test/RTTHREAD/`).


You can change network configurations under `CMakeLists.txt` on the root folder

For extra settings configurable in demos, visit [Customizing Demos](./test/ReadMe.md)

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
