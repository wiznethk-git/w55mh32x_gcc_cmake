# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/IIC/IIC_Software)

add_executable(IIC_Software
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
    ${D}/SYSTEM/iic/bsp_i2c_gpio.c
    ${D}/SYSTEM/iic/bsp_i2c_ee.c

)

target_include_directories(IIC_Software PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
    ${D}/SYSTEM/iic
)

make_hex(IIC_Software)
