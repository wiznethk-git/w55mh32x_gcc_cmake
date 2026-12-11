# Generated from the Keil project: ModuleDemo/WZTOE/11.SMTP/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/11.SMTP")

add_executable(WZTOE_11_SMTP
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/DNS/do_dns.c"
    "${D}/USER/SMTP/smtp.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/rcc/bsp_rcc.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DNS/dns.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
)

target_include_directories(WZTOE_11_SMTP PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DNS"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/DNS"
    "${D}/USER/SMTP"
    "${D}/USER/delay"
    "${D}/USER/rcc"
)

make_hex(WZTOE_11_SMTP)
