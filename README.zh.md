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

<p align="center"><a href="./README.md">English</a> | 简体中文</p>

## 概述

这是一个用于 **WIZnet W55MH32**（Cortex-M3 内核）固件开发的 CMake 模板。项目将厂商标准外设库（SPL）与 `arm-none-eabi-gcc`、Ninja 和 cortex-debug 结合在一起，克隆后无需额外配置即可完成配置、编译、烧录和调试。项目还附带了用于测试的示例程序（Demo）。

仓库结构的原则是：厂商代码（CMSIS、SPL 驱动、DSP 库）保持原样不做修改，应用代码统一放在 `core/` 目录下。

## MCU 信息

| 项目 | 值 |
| ---- | ----- |
| 厂商 | WIZnet |
| 系列 | W55MH32 |
| 内核 | ARM Cortex-M3 |
| FPU | 无（软件浮点） |
| 工具链 | arm-none-eabi-gcc，`nano.specs`（通过 `core/src/syscalls.c` 提供自定义系统调用桩函数） |
| 编译选项 | `-mcpu=cortex-m3 -mthumb -mfloat-abi=soft` |

Flash 与 SRAM 的地址、大小以及段布局定义在 `w55mh32x_flash.ld` 中。参考手册和数据手册位于 `docs/` 目录下。

## 环境要求

| 工具 | 必需 | 版本 | 说明 |
| ---- | -- | ------- | ----- |
| `arm-none-eabi-gcc` | ✅ | 10.3+ | 支持 C11 / C++17 |
| CMake | ✅ | 3.25+ | `CMakeUserPresets.json` 预设 schema v6 所需 |
| Ninja | ✅ | 较新版本即可 | 所有预设均使用 Ninja |
| Visual Studio Code |  | 最新版 | 工作区已附带推荐扩展 |
| pyOCD + WIZ-Link |  | 可选 | 用于烧录 / 调试（通过 `.vscode/launch.json`） |
| `arm-none-eabi-gdb` / `gdb-multiarch` |  | 可选 | 用于烧录 / 调试（通过 `.vscode/launch.json`） |

推荐的 VS Code 扩展会根据 `.vscode/extensions.json` 自动提示安装（Cortex-Debug、CMake Tools、C/C++ IntelliSense、ARM 汇编语法高亮、链接脚本高亮）。

## 安装准备

| 工具 | 版本 | 用途 |
| --- | --- | --- |
| [CMake](https://cmake.org/download/) | ≥ 3.25 | 配置 / 编译 |
| [Ninja](https://ninja-build.org/) | 任意 | 构建后端 |
| [Arm GNU Toolchain](https://learn.arm.com/install-guides/gcc/arm-gnu/)（`arm-none-eabi`） | 较新版本即可 | 编译器、objcopy、gdb |
| [pyOCD](https://pyocd.io/) | 较新版本即可 | 烧录 / 调试（可选） |

> 推荐使用 WSL / Linux 环境。

**Ubuntu / WSL（24.04 及以上）：**
```bash
sudo apt install cmake ninja-build gcc-arm-none-eabi gdb-multiarch
```
> **较旧的 Ubuntu**：apt 自带的 CMake 版本过低（本项目需要 ≥ 3.25）。
>
> 请改用 pip / uv 安装新版：`pip install cmake` 或 `uv tool install cmake`。

**Windows：**
```powershell
winget install Kitware.CMake Ninja-build.Ninja
```
从上面的链接安装 Arm GNU Toolchain，并勾选 *"Add path to environment variable"*（添加到环境变量 PATH）。

## 项目结构

```text
.
├── CMakeLists.txt              根工程 + 可执行目标（core 的源文件在此添加）
├── CMakeUserPresets.json.example  预设模板 → 复制为 CMakeUserPresets.json
├── cmake/
│   ├── gcc-arm-none-eabi.cmake 工具链文件（cortex-m3，软件浮点）
│   └── w55mh32/
│       └── CMakeLists.txt      打包 SPL + CMSIS 的 INTERFACE 库
│
├── core/                       你的主应用程序
│   ├── inc/                    应用头文件（main.h、*_it.h、conf）
│   └── src/                    main.c、w55mh32_it.c、w55mh32_msp.c、
│                               syscalls.c + sysmem.c（newlib 桩函数）
├── lib/
│   └── w55mh32-sdk/            以子模块形式引入的 W55MH32-Reference-Code 仓库
│       ├── ModuleDemo/         原始 Keil 示例代码
│       └── Libraries/
│           ├── CMSIS           CMSIS 系统 / 内核源码
│           ├── CORE            Cortex-M3 库 + GCC/Keil 启动文件（向量表、SystemInit）
│           ├── ioLibrary       以太网 API
│           ├── JLINK_Ini       J-Link 相关文件
│           └── W55MH32Lib      W55MH32 外设 API
│
├── test/                       GCC 示例测试目录（用 CMakeLists 编译 Keil 示例代码）
├── tools/                      基于 pyOCD 的烧录工具（详见其中的 ReadMe）
├── docs/                       参考手册 + 数据手册（PDF）
├── w55mh32x_flash.ld           GNU LD 链接脚本（Flash + SRAM 布局）
└── .vscode/                    团队共享的 tasks、launch、IntelliSense 配置
```

## 快速开始


```bash
# 1. 克隆
git clone https://gitee.com/wiznet-hk/w55mh32x_gcc_cmake.git
cd w55mh32x_gcc_cmake

# 2. 获取 SDK 子模块
# !! 编辑 .gitmodules：url = https://gitee.com/wiznet-hk/W55MH32-Reference-code.git !!
git submodule sync --recursive
git submodule update --init --recursive

# 3. 创建本地预设（必需 —— 见下文“本地预设”）
cp CMakeUserPresets.json.example CMakeUserPresets.json
#    然后修改 ARM_TOOLCHAIN_DIR，并删除所有 // 注释行

# 4. 配置（Debug）
cmake --preset debug

# 5. 编译
cmake --build --preset debug

# 附加：编译示例程序
cmake --preset demo
cmake --build --preset demo --target DAC_OutAudio

# 6. 输出文件
#    build/debug/w55mh32x_vscode_basic.elf
#    build/debug/w55mh32x_vscode_basic.hex
#    build/debug/w55mh32x_vscode_basic.bin

# 7. 烧录
# 以下任选一种方式：
#    1：将 .hex 文件直接拖放到 DAPLink 磁盘
#    2：使用 tools 中的 pyOCD
#    3：在 VS Code 中启动调试器
```

你自己的代码应放在 *core/* 目录下，当前该目录中是一个 HTTP 服务器示例。

将 `debug` / `demo` 换成 `release` 即可得到优化后的构建（注意：`release` 只编译 core 应用，不编译示例）。

*注意*：
core 构建需要的额外源文件，请在根目录的 `CMakeLists.txt` 中添加。

## 本地预设（必需）

构建预设（`debug` / `release` / `demo`）位于 `CMakeUserPresets.json` 中。该文件已被 **gitignore**，这样各自机器上的工具链路径不会被提交到共享仓库。刚克隆的仓库中没有 `CMakeUserPresets.json`，因此在配置之前必须先从模板创建，否则 CMake 会报告找不到预设：

```bash
cp CMakeUserPresets.json.example CMakeUserPresets.json
```

然后编辑 `CMakeUserPresets.json`：

1. 将 `ARM_TOOLCHAIN_DIR` 设置为你自己的 `arm-none-eabi-gcc` 的 `bin/` 目录；如果工具链已在 `PATH` 中，也可以直接删除这一行。
1. 删除所有 `// ...` 注释行 —— 务必删除全部注释，否则预设文件无法被正确解析。

启用 `cmake.useCMakePresets` 后，在 VS Code 的 CMake Tools 扩展中选择 `debug` / `release` 预设时，会自动读取 `ARM_TOOLCHAIN_DIR`。

在 VS Code 中按 `Ctrl+Shift+B` 运行默认的 **Build (debug)** 任务。任务列表中还提供 **CMake: configure** 和 **Clean** 任务。烧录和调试由 `.vscode/launch.json` 中的 Cortex-Debug 启动配置完成（pyOCD + WIZ-Link，或 J-Link）。

> **注意：** 所有构建预设都位于 `CMakeUserPresets.json` 中。刚克隆的仓库中没有该文件，请先按上文 **本地预设** 创建它，
> 否则 `Ctrl+Shift+B`、CMake Tools 图形界面以及 `cmake --preset ...` 都会因找不到预设而失败。

在 VS Code 中切换要调试的构建：
1) 按 `Ctrl+Shift+P`，选择 `CMake: Select Configure Preset`（请确保已运行过 `cmake --preset xx`）
2) 按 `Ctrl+Shift+P`，选择 `CMake: Select Build Preset`，以对应正确的 .elf
   （构建预设列表只显示属于当前配置预设的项，所以请先选配置预设）
3) 启动调试器

## Gitee 用户

`.gitmodules` 中的 SDK 子模块默认指向 GitHub。从 Gitee 克隆时，请先把链接改为：
`https://gitee.com/wiznet-hk/W55MH32-Reference-code.git`，然后执行：

```bash
git submodule sync
git submodule update --init
```

## 示例测试

SDK 中的每个 ModuleDemo 都是一个独立的 CMake 目标。使用 `demo` 预设配置一次后，即可按名称编译任意目标：

```bash
cmake --preset demo
cmake --build --preset demo --target <target>     # 例如 --target GPIO_IOOut
```

输出文件位于 `build/demo/`。完整的目标列表、网络设置以及如何定制示例，请参阅 [test/ReadMe.md](./test/ReadMe.md)。

## 许可证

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
