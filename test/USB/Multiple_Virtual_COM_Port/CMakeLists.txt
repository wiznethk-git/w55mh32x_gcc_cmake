# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/USB/Multiple_Virtual_COM_Port)

add_executable(USB_Multiple_VCP
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c

    ${D}/USB/CONFIG/hw_config.c
    ${D}/USB/CONFIG/loop_buf.c
    ${D}/USB/CONFIG/usb_desc.c
    ${D}/USB/CONFIG/usb_endp.c
    ${D}/USB/CONFIG/usb_istr.c
    ${D}/USB/CONFIG/usb_prop.c
    ${D}/USB/CONFIG/usb_pwr.c

    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_core.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_init.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_int.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_mem.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_regs.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/usb_sil.c
)

target_include_directories(USB_Multiple_VCP PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
    ${D}/USB/CONFIG
    ${D}/USB/W55MH32_USB-FS-Device_Driver/inc
)

make_hex(USB_Multiple_VCP)
