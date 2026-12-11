# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/TIM/TIM_Touch)

add_executable(TIM_Touch
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
    ${D}/SYSTEM/touch/tpad.c
)

target_include_directories(TIM_Touch PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
    ${D}/SYSTEM/touch
)

target_compile_definitions(TIM_Touch PRIVATE PIN64_BOARD)

make_hex(TIM_Touch)
