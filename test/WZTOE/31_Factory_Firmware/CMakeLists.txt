# Generated from the Keil project: ModuleDemo/WZTOE/31.factory_firmware/Project/Project.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/31.factory_firmware")

add_executable(WZTOE_31_Factory_Firmware
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${D}/USER/system_w55mh32.c"
    "${D}/USER/w55mh32_it.c"
    "${D}/USER/wiz_interface/wiz_interface.c"
    "${D}/USER/tim/bsp_tim.c"
    "${D}/USER/uart/bsp_uart.c"
    "${D}/USER/delay/delay.c"
    "${D}/USER/eeprom/eeprom.c"
    # "${CMAKE_CURRENT_LIST_DIR}/user_web/userHandler.c"
    "${D}/USER/user_web/userHandler.c"
    "${D}/USER/gpio/user_gpio.c"
    "${CMAKE_CURRENT_LIST_DIR}/aht20/aht20.c"   # local copy: volatile delay loop
    "${D}/USER/rcc/user_rcc.c"
    "${D}/USER/USB/user_usb.c"
    # "${CMAKE_CURRENT_LIST_DIR}/sdio/user_sdio.c"
    "${D}/USER/sdio/user_sdio.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
    "${D}/USER/httpServer/httpParser.c"
    "${D}/USER/httpServer/httpServer.c"
    "${D}/USER/httpServer/httpUtil.c"
    # USB FS device (virtual COM)
    "${D}/USER/USB/CONFIG/hw_config.c"
    "${D}/USER/USB/CONFIG/usb_desc.c"
    "${D}/USER/USB/CONFIG/usb_endp.c"
    "${D}/USER/USB/CONFIG/usb_istr.c"
    "${D}/USER/USB/CONFIG/usb_prop.c"
    "${D}/USER/USB/CONFIG/usb_pwr.c"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/src/usb_core.c"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/src/usb_init.c"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/src/usb_int.c"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/src/usb_mem.c"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/src/usb_regs.c"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/src/usb_sil.c"
    # SD card + FatFs
    "${D}/USER/sdio/fatfs/diskio.c"
    "${D}/USER/sdio/fatfs/ff.c"
    "${D}/USER/sdio/fatfs/option/cc936.c"
    "${D}/USER/sdio/sdio/bsp_sdio_sdcard.c"
    "${D}/USER/sdio/sdio/sdio_test.c"
)

target_include_directories(WZTOE_31_Factory_Firmware PRIVATE
    "${D}/USER"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
    "${D}/USER/wiz_interface"
    "${D}/USER/tim"
    "${D}/USER/uart"
    "${D}/USER/delay"
    "${D}/USER/httpServer"
    "${D}/USER/eeprom"
    "${D}/USER/user_web"
    "${D}/USER/gpio"
    "${D}/USER/aht20"
    "${D}/USER/USB/CONFIG"
    "${D}/USER/USB/W55MH32_USB-FS-Device_Driver/inc"
    "${D}/USER/rcc"
    "${D}/USER/USB"
    "${D}/USER/sdio/fatfs"
    "${D}/USER/sdio/sdio"
    "${D}/USER/sdio"
)

# Keil keyword used in the SDK sources; GCC spelling
target_compile_definitions(WZTOE_31_Factory_Firmware PRIVATE "__weak=__attribute__((weak))")

make_hex(WZTOE_31_Factory_Firmware)
