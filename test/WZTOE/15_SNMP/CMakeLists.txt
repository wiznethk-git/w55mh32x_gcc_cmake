# Generated from the Keil project: ModuleDemo/WZTOE/15.SNMP/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/15.SNMP")

add_executable(WZTOE_15_SNMP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/led/bsp_led.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/snmp/snmp_custom.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/SNMP/snmp.c"
)

target_include_directories(WZTOE_15_SNMP PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/SNMP"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/led"
    "${D}/USER/delay"
    "${D}/USER/snmp"
    "${D}/USER/rcc"
)

make_hex(WZTOE_15_SNMP)
