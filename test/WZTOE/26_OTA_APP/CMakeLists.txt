# Generated from the Keil project: ModuleDemo/WZTOE/26.Host computer configuration and OTA/APP/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/26.Host computer configuration and OTA/APP")

add_executable(WZTOE_26_OTA_APP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${CMAKE_CURRENT_LIST_DIR}/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${D}/USER/udp_config/udp_config.c"
    "${D}/USER/flash/flash.c"
    "${D}/USER/ota/fw_update.c"
    "${D}/USER/config/config.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
)

target_include_directories(WZTOE_26_OTA_APP PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/delay"
    "${D}/USER/rcc"
    "${D}/USER/udp_config"
    "${D}/USER/flash"
    "${D}/USER/ota"
    "${D}/USER/config"
)

make_hex(WZTOE_26_OTA_APP
    LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/test/IAP/APP_Test/w55mh32x_flash_app.ld   # ORIGIN 0x08010000
)
