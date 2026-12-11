# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/IAP/APP_Test)

add_executable(APP_Test
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${CMAKE_CURRENT_LIST_DIR}/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
)

target_include_directories(APP_Test PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
)

make_hex(APP_Test LINKER_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/w55mh32x_flash_app.ld)
