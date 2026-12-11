<p align="center">English | <a href="./README.zh.md">简体中文</a></p>

## Demo List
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


## Customising demos (`test/`)

The demo sources stay untouched in the SDK submodule (`lib/w55mh32-sdk`). Everything you are meant to edit lives under `test/`:

```
test/
├── CMakeLists.txt            # make_hex() + one add_subdirectory() per demo
├── <Group>/<Demo>/
│   ├── CMakeLists.txt        # which source files this demo builds
│   ├── main.c                # local copy of the demo's main.c (WZTOE demos)
│   └── ...                   # other local copies, e.g. MQTT/do_mqtt.c
└── RTTHREAD/                 # startup + linker script for the RT-Thread demos
```

**1. Network settings (all WZTOE demos)** — set once in the root `CMakeLists.txt`, they are passed to every demo as compile definitions:

| Variable | Value | Example |
| --- | --- | --- |
| `WIZ_MAC` | MAC address | "02:00:00:12:34:56" |
| `WIZ_NET_IP` / `WIZ_NET_GW` / <br> `WIZ_NET_SN` / `WIZ_NET_DNS` | Network Configs | "192.168.1.12" |
| `WIZ_NET_DHCP` | DHCP settings | `NETINFO_DHCP` or `NETINFO_STATIC` |
| `WIZ_PEER_IP` | Target Server  | "192.168.1.12" |

> On empty, it just reference ModuleDemo/main default values

Reconfigure (`cmake --preset demo`) after changing them.

**2. Per-demo settings and credentials** — edit the local copies in the demo's folder, not the SDK:

| Demo | File | What to change |
| --- | --- | --- |
| any WZTOE demo | `test/WZTOE/<demo>/main.c` | ports, server names, demo-specific settings |
| `WZTOE_22_MQTT_Aliyun` | `test/WZTOE/22_MQTT_Aliyun/MQTT/do_mqtt.c` | `mqtt_params`: `mqttHostUrl`, `clientid`, `username`, `passwd`, `pubtopic` / `subtopic` |
| `WZTOE_23_MQTT_S_OneNET` | `test/WZTOE/23_MQTT_S_OneNET/MQTT/do_mqtt.c` | `mqtt_params`: `clientid` (device name), `username` (product ID), `passwd` (token), topics |
| `WZTOE_33_MQTTS_adafruit_io` | `test/WZTOE/33_MQTTS_adafruit_io/MQTT/do_mqtt.c` | `mqtt_params`: `clientid`, `username` (Adafruit IO user), `passwd` (AIO key), feed topics |
| `WZTOE_32_TLS` | `test/WZTOE/32_TLS/tls_user_config.h` | extra mbedTLS options (cipher suites, curves) |

> **Never commit real credentials.** Use placeholders in the repo and keep your own values local.

**3. Changing any other SDK file** — copy it into the demo's folder and point the demo's `CMakeLists.txt` at the copy:

Some files are copied from ModuleDemo to test directory for keil-to-gcc change.

```cmake
add_executable(WZTOE_11_SMTP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"
    "${CMAKE_CURRENT_LIST_DIR}/smtp.c"      # local copy (was "${D}/USER/SMTP/smtp.c")
    ...
)
```

This keeps the submodule clean, so `git submodule update` never conflicts with your changes.

To override a **header**, either:
1. Copy and add folders from `ModuleDemo/` to `test/`, then add to `test/<Peripheral>/<Example>/CMakeLists.txt`. (Maintainers preferred)
2. Directly change the file in `ModuleDemo/`

**4. Adding a new demo** — create `test/<Group>/<Demo>/CMakeLists.txt` (`add_executable(...)` with the SDK paths, `target_include_directories(...)`, then `make_hex(<Demo>)`) and add `add_subdirectory(<Group>/<Demo>)` to `test/CMakeLists.txt`. `make_hex()` adds the GCC startup file, syscalls, peripheral library, linker options and the `.hex`/`.bin` output. Optional arguments: `LINKER_SCRIPT <file>` (e.g. IAP layouts), `STARTUP <file>`, `NO_KEIL_RETARGET`.
