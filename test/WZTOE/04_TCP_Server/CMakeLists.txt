# Generated from the Keil project: ModuleDemo/WZTOE/4.TCP_Server/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/4.TCP_Server")

add_executable(WZTOE_04_TCP_Server
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/Loopback/loopback.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
)

target_include_directories(WZTOE_04_TCP_Server PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/Loopback"
    "${D}/USER/delay"
    "${D}/USER/rcc"
)

make_hex(WZTOE_04_TCP_Server)
