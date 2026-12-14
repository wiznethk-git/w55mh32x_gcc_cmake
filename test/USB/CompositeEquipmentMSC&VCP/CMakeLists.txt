# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/USB/CompositeEquipmentMSC&VCP)

# Every .c in these folders is part of the Keil project, so a glob keeps the list short.
file(GLOB SRC CONFIGURE_DEPENDS
    ${D}/USER/*.c
    ${D}/SYSTEM/delay/*.c
    ${D}/USB/CONFIG/*.c
    ${D}/USB/W55MH32_USB-FS-Device_Driver/src/*.c
)

add_executable(USB_MSC_and_VCP ${SRC})

target_include_directories(USB_MSC_and_VCP PRIVATE
    ${D}/USER
    ${D}/SYSTEM/delay
    ${D}/USB/CONFIG
    ${D}/USB/W55MH32_USB-FS-Device_Driver/inc
)

# No printf in this demo (USART1/2 are bridged to the two VCPs), so no Keil fputc bridge.
make_hex(USB_MSC_and_VCP NO_KEIL_RETARGET)

# The USB disk lives in internal flash from 0x08008000 (Internal_Flash.c), so the firmware
# must stay below 32 KB. make_hex() forces float printf in (-u _printf_float, ~8 KB) which
# this demo never uses: take it out again for this target only.
get_target_property(OPTS USB_MSC_and_VCP LINK_OPTIONS)
list(REMOVE_ITEM OPTS -u _printf_float)
set_target_properties(USB_MSC_and_VCP PROPERTIES LINK_OPTIONS "${OPTS}")
