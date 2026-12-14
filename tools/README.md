<p align="center">English | <a href="./README.zh.md">简体中文</a></p>

This folder allows you to flash hex files generated to the *W55MH32L/Q* board using **Python Lib `pyocd`** or **JLinkExe**.

## pyOCD
Prerequisites:
- Python
- [pyocd](https://pyocd.io/docs/installing.html)

Installations:

1. Create venv and install required libraries.
```bash
python -m venv virt/

source virt/bin/activate        # Linux
source virt/Scripts/activate    # Windows

pip install -r requirements.txt
```

2. Copy .rules file to /etc/udev/rules.d and reload.
```bash
sudo cp 50-cmsis-dap.rules /etc/udev/rules.d/
sudo udevadm control --reload
sudo udevadm trigger
```
> **Note:** the rule matches DAPLink's USB vendor ID `0d28`.
> If after reloading `pyocd list` says
>   *"No available debug probes are connected"* (or`LIBUSB_ERROR_ACCESS`) but `sudo pyocd list` finds the probe,
> your probe uses a  different vendor ID. Find it with:
> ```bash
> sudo apt update && sudo apt install usbutils
> lsusb
> # e.g.  ID 0d28:0204 NXP ARM mbed   ->  VID = 0d28
> ```
> Replace `0d28` in `50-cmsis-dap.rules` with your VID, copy it again, reload,
> and replug the board.
>
> **WSL:** the probe is invisible until attached from Windows (admin PowerShell):
> `usbipd bind --busid <id>` once, then `usbipd attach --wsl --busid <id>`.


Flashing firmware:

1. Ensure pyocd.yaml chooses the correct chip in target (w55mh32l/w55mh32q)
```yaml
pack: WIZnet.W55MH32_DFP.1.0.0.pack
target_override: w55mh32l # or w55mh32q
```
2. Flash the desired firmware as follow
```bash
pyocd load ../build/demo/WZTOE_31_Factory_Firmware.hex
```

> **pyOCD ≥ 0.47 + Cortex-Debug 1.12:** pyOCD's "ready" message changed, so
> Cortex-Debug times out. `launch.json` sets `overrideGDBServerStartedRegex` to fix it.
> pyOCD ≥ 0.47 is also required when SEGGER J-Link software ≥ V10 is installed.



## J-Link

Prerequisite:
- [J-Link Software and Documentation Pack](https://www.segger.com/downloads/jlink/)
  (old J-Link V8 probes: tick **Use Legacy USB Driver** during installation)

### 1. Why an extra step?

J-Link only knows the chips in SEGGER's own list, and the W55MH32 is not in it.
Without help it can connect as a generic `Cortex-M3`, but it **cannot write flash**
("Writing target memory failed").

`tools/jlink/WIZnet.W55MH32_DFP.1.0.0/` contains the two files that teach J-Link the chip:

| File | What it is |
| --- | --- |
| `W55MH32.xml` | Device description: name `W55MH32`, Cortex-M3, RAM and flash addresses |
| `W55MH32.FLM` | Flash algorithm (taken from the WIZnet pack, `CMSIS/Flash/W55MH32.FLM`) |

### 2. Copy them to SEGGER's device folder

Both files must stay together in the same folder.

**Linux / WSL:**
```bash
mkdir -p ~/.config/SEGGER/JLinkDevices/WIZnet/W55MH32
cp jlink/WIZnet.W55MH32_DFP.1.0.0/* ~/.config/SEGGER/JLinkDevices/WIZnet/W55MH32/
```

**Windows (PowerShell, run inside `tools/`):**
```powershell
New-Item -ItemType Directory -Force "$env:APPDATA\SEGGER\JLinkDevices\WIZnet\W55MH32"
Copy-Item jlink\WIZnet.W55MH32_DFP.1.0.0\* "$env:APPDATA\SEGGER\JLinkDevices\WIZnet\W55MH32\"
```

Restart any open J-Link program afterwards, so it reads the new device.

### 3. Flash with J-Link Commander

Start `JLinkExe` (Linux) or `JLink.exe` (Windows), then:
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
`r` + `g` reset the chip and start the program; `qc` quits.

### Troubleshooting

- `Unknown device` → the files are not in the folder above, or J-Link was not restarted.
- `Could not connect to the target device` → check wiring (VTref, GND, SWDIO = PA13, SWCLK = PA14, RESET = NRST)
  and keep the speed low. On the EVB, the onboard DAPLink shares these pins and can disturb an external J-Link.
- At the `TIF>` prompt type the letter `S` (SWD), not a number.
