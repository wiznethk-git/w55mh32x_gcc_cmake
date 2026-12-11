This folder allows you to flash hex files generated to the *W55MH32L/Q* board using **Python Lib `pyocd`** in Linux.

Prerequisites:
- Python
- [pyocd](https://pyocd.io/docs/installing.html)

Installtions:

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
> sudo apt update && sudo apt install usbutil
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
