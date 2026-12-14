# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/USB/Device_Firmware_Upgrade)

add_executable(USB_DFU
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c

    ${D}/USB/CONFIG/hw_config.c
    ${D}/USB/CONFIG/dfu_mal.c
    ${D}/USB/CONFIG/flash_if.c
    ${D}/USB/CONFIG/opt_if.c
    ${D}/USB/CONFIG/usb_istr.c
    ${D}/USB/CONFIG/usb_prop.c
    ${D}/USB/CONFIG/usb_pwr.c
    ${D}/USB/CONFIG/usb_desc.c

    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_core.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_init.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_int.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_mem.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_regs.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_sil.c
)

target_include_directories(USB_DFU PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/USB/CONFIG
    ${D}/USB/W55MH32_USB-FS-Device_Driver/inc
)

make_hex(USB_DFU)
