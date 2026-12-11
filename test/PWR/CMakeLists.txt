# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/PWR/PWR_Stop)

add_executable(PWR_Stop
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
)

target_include_directories(PWR_Stop PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
)

make_hex(PWR_Stop)
