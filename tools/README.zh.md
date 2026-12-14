<p align="center"><a href="./README.md">English</a> | 简体中文</p>

本目录用于通过 **Python 库 `pyocd`** 或 **JLinkExe** 将生成的 hex 文件烧录到 *W55MH32L/Q* 开发板。

## pyOCD
前置条件：
- Python
- [pyocd](https://pyocd.io/docs/installing.html)

安装步骤：

1. 创建虚拟环境（venv）并安装所需的库。
```bash
python -m venv virt/

source virt/bin/activate        # Linux
source virt/Scripts/activate    # Windows

pip install -r requirements.txt
```

2. 将 .rules 文件复制到 /etc/udev/rules.d 并重新加载。
```bash
sudo cp 50-cmsis-dap.rules /etc/udev/rules.d/
sudo udevadm control --reload
sudo udevadm trigger
```
> **注意：** 该规则匹配 DAPLink 的 USB 厂商 ID（VID）`0d28`。
> 如果重新加载后 `pyocd list` 提示
>   *"No available debug probes are connected"*（或 `LIBUSB_ERROR_ACCESS`），但 `sudo pyocd list` 能找到调试器，
> 说明你的调试器使用的是其他厂商 ID。可通过以下方式查找：
> ```bash
> sudo apt update && sudo apt install usbutils
> lsusb
> # 例如  ID 0d28:0204 NXP ARM mbed   ->  VID = 0d28
> ```
> 将 `50-cmsis-dap.rules` 中的 `0d28` 替换为你的 VID，重新复制、重新加载，
> 然后重新插拔开发板。
>
> **WSL：** 在 Windows 端附加之前，WSL 中看不到调试器（使用管理员 PowerShell）：
> 先执行一次 `usbipd bind --busid <id>`，之后每次执行 `usbipd attach --wsl --busid <id>`。


烧录固件：

1. 确认 pyocd.yaml 中的 target 选择了正确的芯片（w55mh32l / w55mh32q）
```yaml
pack: WIZnet.W55MH32_DFP.1.0.0.pack
target_override: w55mh32l # 或 w55mh32q
```
2. 按如下方式烧录目标固件
```bash
pyocd load ../build/demo/WZTOE_31_Factory_Firmware.hex
```

> **pyOCD ≥ 0.47 + Cortex-Debug 1.12：** pyOCD 的“就绪”提示信息有变化，
> 导致 Cortex-Debug 等待超时。`launch.json` 中设置了 `overrideGDBServerStartedRegex` 来解决此问题。
> 如果安装了 SEGGER J-Link 软件 ≥ V10，也需要 pyOCD ≥ 0.47。


## J-Link

前置条件：
- [J-Link Software and Documentation Pack](https://www.segger.com/downloads/jlink/)
  （旧款 J-Link V8 调试器：安装时请勾选 **Use Legacy USB Driver**）

### 1. 为什么需要额外步骤？

J-Link 只认识 SEGGER 官方列表中的芯片，而 W55MH32 不在其中。
不做处理时，它只能以通用 `Cortex-M3` 身份连接，但**无法写入 Flash**
（提示 "Writing target memory failed"）。

`tools/jlink/WIZnet.W55MH32_DFP.1.0.0/` 中包含让 J-Link 识别该芯片的两个文件：

| 文件 | 说明 |
| --- | --- |
| `W55MH32.xml` | 设备描述：名称 `W55MH32`、Cortex-M3 内核、RAM 和 Flash 地址 |
| `W55MH32.FLM` | Flash 烧录算法（取自 WIZnet pack 中的 `CMSIS/Flash/W55MH32.FLM`） |

### 2. 复制到 SEGGER 的设备目录

两个文件必须放在同一个目录中。

**Linux / WSL：**
```bash
mkdir -p ~/.config/SEGGER/JLinkDevices/WIZnet/W55MH32
cp jlink/WIZnet.W55MH32_DFP.1.0.0/* ~/.config/SEGGER/JLinkDevices/WIZnet/W55MH32/
```

**Windows（PowerShell，在 `tools/` 目录下运行）：**
```powershell
New-Item -ItemType Directory -Force "$env:APPDATA\SEGGER\JLinkDevices\WIZnet\W55MH32"
Copy-Item jlink\WIZnet.W55MH32_DFP.1.0.0\* "$env:APPDATA\SEGGER\JLinkDevices\WIZnet\W55MH32\"
```

复制完成后，请重启已打开的 J-Link 程序，使其读取新设备。

### 3. 使用 J-Link Commander 烧录

启动 `JLinkExe`（Linux）或 `JLink.exe`（Windows），然后输入：
```
device W55MH32
si SWD
speed 1000
connect
loadfile ../build/demo/WZTOE_31_Factory_Firmware.hex
r
g
qc
```
`r` + `g` 用于复位芯片并运行程序；`qc` 用于退出。

### 常见问题

- `Unknown device` → 文件不在上述目录中，或 J-Link 没有重启。
- `Could not connect to the target device` → 检查接线（VTref、GND、SWDIO = PA13、SWCLK = PA14、RESET = NRST），
  并保持较低的速度。在 EVB 上，板载 DAPLink 与这些引脚共用，可能干扰外接的 J-Link。
- 在 `TIF>` 提示符处请输入字母 `S`（SWD），不要输入数字。
