### Customising demos (`test/`)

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

| Variable | Meaning | Empty value |
| --- | --- | --- |
| `WIZ_MAC` | MAC address, e.g. `02:00:00:12:34:56` (must be unicast: first byte even) | keep the demo's own MAC |
| `WIZ_NET_IP` / `WIZ_NET_GW` / `WIZ_NET_SN` / `WIZ_NET_DNS` | static IP, gateway, subnet mask, DNS | keep the demo's default |
| `WIZ_NET_DHCP` | `NETINFO_DHCP` or `NETINFO_STATIC` | keep the demo's choice |
| `WIZ_PEER_IP` | your PC / test server, used by the client demos | keep the demo's default |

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

```cmake
add_executable(WZTOE_11_SMTP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"
    "${CMAKE_CURRENT_LIST_DIR}/smtp.c"      # local copy (was "${D}/USER/SMTP/smtp.c")
    ...
)
```

This keeps the submodule clean, so `git submodule update` never conflicts with your changes. To override a **header**, copy the `.c` files that include it as well: a quoted `#include "x.h"` looks in the including file's own folder first.

**4. Adding a new demo** — create `test/<Group>/<Demo>/CMakeLists.txt` (`add_executable(...)` with the SDK paths, `target_include_directories(...)`, then `make_hex(<Demo>)`) and add `add_subdirectory(<Group>/<Demo>)` to `test/CMakeLists.txt`. `make_hex()` adds the GCC startup file, syscalls, peripheral library, linker options and the `.hex`/`.bin` output. Optional arguments: `LINKER_SCRIPT <file>` (e.g. IAP layouts), `STARTUP <file>`, `NO_KEIL_RETARGET`.
