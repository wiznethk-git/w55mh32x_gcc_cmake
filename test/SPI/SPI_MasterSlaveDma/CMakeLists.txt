# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/SPI/SPI_MasterSlaveDma)

add_executable(SPI_MasterSlaveDma
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
)

target_include_directories(SPI_MasterSlaveDma PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
)

make_hex(SPI_MasterSlaveDma)
