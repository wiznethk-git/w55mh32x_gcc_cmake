# Generated from the Keil project: ModuleDemo/WZTOE/14.TFTP/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/14.TFTP")

add_executable(WZTOE_14_TFTP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${CMAKE_CURRENT_LIST_DIR}/TFTP/tftp_client.c"
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/TFTP/netutil.c"
    # "${D}/USER/TFTP/tftp_client.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
    "${D}/USER/TFTP/tftp.c"
)

target_include_directories(WZTOE_14_TFTP PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/TFTP"
    "${D}/USER/delay"
    "${D}/USER/rcc"
)

# Replace the header for client IP
target_include_directories(WZTOE_14_TFTP BEFORE PRIVATE "${CMAKE_CURRENT_LIST_DIR}/TFTP")


make_hex(WZTOE_14_TFTP)
