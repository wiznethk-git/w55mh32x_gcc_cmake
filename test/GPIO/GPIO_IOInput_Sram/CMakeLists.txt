# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/GPIO/GPIO_IOInput_Sram)

add_executable(GPIO_IOInput_Sram
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
)

target_include_directories(GPIO_IOInput_Sram PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
)

make_hex(GPIO_IOInput_Sram LINKER_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/w55mh32_flash_vtram.ld)
