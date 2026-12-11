<p align="center"><a href="./README.md">English</a> | 简体中文</p>

## 示例列表
### 外设示例

| 分组 | `--target` 取值 |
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

### WZTOE（以太网）示例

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

¹ Bootloader（`0x08000000`）+ 应用程序（`0x08010000`）；先烧录 BOOT，再通过网络上传 APP（UDP 1460 / TCP 30000 OTA 协议）。<br>
² 运行在 RT-Thread Nano 上（使用 `test/RTTHREAD/` 下独立的启动文件和链接脚本）。


网络配置可在根目录的 `CMakeLists.txt` 中修改（详见下文“定制示例”第 1 点）。


## 定制示例（`test/`）

示例源码保持原样，存放在 SDK 子模块（`lib/w55mh32-sdk`）中。所有需要你修改的内容都位于 `test/` 下：

```
test/
├── CMakeLists.txt            # make_hex() + 每个示例一行 add_subdirectory()
├── <Group>/<Demo>/
│   ├── CMakeLists.txt        # 该示例要编译哪些源文件
│   ├── main.c                # 示例 main.c 的本地副本（WZTOE 示例）
│   └── ...                   # 其他本地副本，例如 MQTT/do_mqtt.c
└── RTTHREAD/                 # RT-Thread 示例用的启动文件 + 链接脚本
```

**1. 网络设置（所有 WZTOE 示例）** —— 在根目录 `CMakeLists.txt` 中设置一次，会以编译宏的形式传给每个示例：

| 变量 | 含义 | 示例 |
| --- | --- | --- |
| `WIZ_MAC` | MAC 地址 | "02:00:00:12:34:56" |
| `WIZ_NET_IP` / `WIZ_NET_GW` / <br> `WIZ_NET_SN` / `WIZ_NET_DNS` | IP / 网关 / 子网掩码 / DNS | "192.168.1.12" |
| `WIZ_NET_DHCP` | DHCP 设置 | `NETINFO_DHCP` 或 `NETINFO_STATIC` |
| `WIZ_PEER_IP` | 目标服务器（客户端示例连接的 PC / 服务器） | "192.168.1.12" |

> 留空时，使用 ModuleDemo 中 main.c 的默认值。

修改后需要重新配置（`cmake --preset demo`）。

**2. 单个示例的设置与凭据** —— 修改示例目录中的本地副本，而不是 SDK 中的文件：

| 示例 | 文件 | 修改内容 |
| --- | --- | --- |
| 任意 WZTOE 示例 | `test/WZTOE/<demo>/main.c` | 端口、服务器名称、示例特有的设置 |
| `WZTOE_22_MQTT_Aliyun` | `test/WZTOE/22_MQTT_Aliyun/MQTT/do_mqtt.c` | `mqtt_params`：`mqttHostUrl`、`clientid`、`username`、`passwd`、`pubtopic` / `subtopic` |
| `WZTOE_23_MQTT_S_OneNET` | `test/WZTOE/23_MQTT_S_OneNET/MQTT/do_mqtt.c` | `mqtt_params`：`clientid`（设备名称）、`username`（产品 ID）、`passwd`（token）、主题 |
| `WZTOE_33_MQTTS_adafruit_io` | `test/WZTOE/33_MQTTS_adafruit_io/MQTT/do_mqtt.c` | `mqtt_params`：`clientid`、`username`（Adafruit IO 用户名）、`passwd`（AIO key）、feed 主题 |
| `WZTOE_32_TLS` | `test/WZTOE/32_TLS/tls_user_config.h` | 额外的 mbedTLS 选项（加密套件、椭圆曲线） |

> **切勿提交真实凭据。** 仓库中只保留占位符，自己的真实值保存在本地。

**3. 修改其他 SDK 文件** —— 将文件复制到示例目录中，并让该示例的 `CMakeLists.txt` 指向这个副本：

部分文件已经从 ModuleDemo 复制到 test 目录，用于 Keil 到 GCC 的适配修改。

```cmake
add_executable(WZTOE_11_SMTP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"
    "${CMAKE_CURRENT_LIST_DIR}/smtp.c"      # 本地副本（原为 "${D}/USER/SMTP/smtp.c"）
    ...
)
```

这样子模块始终保持干净，`git submodule update` 永远不会与你的修改产生冲突。

要覆盖某个**头文件**，可以：
1. 将 `ModuleDemo/` 中的相应目录复制到 `test/`，然后在 `test/<Peripheral>/<Example>/CMakeLists.txt` 中添加。（维护者推荐）
2. 直接修改 `ModuleDemo/` 中的文件（会使子模块变为“已修改”状态）

**4. 添加新示例** —— 创建 `test/<Group>/<Demo>/CMakeLists.txt`（包含使用 SDK 路径的 `add_executable(...)`、`target_include_directories(...)`，最后调用 `make_hex(<Demo>)`），并在 `test/CMakeLists.txt` 中加入 `add_subdirectory(<Group>/<Demo>)`。`make_hex()` 会自动添加 GCC 启动文件、syscalls、外设库、链接选项，以及 `.hex` / `.bin` 输出。可选参数：`LINKER_SCRIPT <file>`（例如 IAP 的内存布局）、`STARTUP <file>`、`NO_KEIL_RETARGET`。
