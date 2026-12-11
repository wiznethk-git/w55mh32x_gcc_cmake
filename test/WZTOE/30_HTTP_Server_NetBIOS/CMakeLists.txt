# Generated from the Keil project: ModuleDemo/WZTOE/30.HTTP_Server&NetBIOS/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/30.HTTP_Server&NetBIOS")

add_executable(WZTOE_30_HTTP_Server_NetBIOS
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/eeprom/eeprom.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${D}/USER/netbios/netbios.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
    "${D}/USER/httpServer/httpParser.c"
    "${D}/USER/httpServer/httpServer.c"
    "${D}/USER/httpServer/httpUtil.c"
)

target_include_directories(WZTOE_30_HTTP_Server_NetBIOS PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/delay"
    "${D}/USER/httpServer"
    "${D}/USER/eeprom"
    "${D}/USER/rcc"
    "${D}/USER/netbios"
)

make_hex(WZTOE_30_HTTP_Server_NetBIOS)
