# INTERFACE library bundling W55MH32 CMSIS device + Standard Peripheral Library.
# Application targets pull this in via target_link_libraries(<app> PRIVATE w55mh32x_hal).

add_library(w55mh32x_hal INTERFACE)

target_sources(w55mh32x_hal INTERFACE
    # CMSIS / system — vendor copy kept under drivers/, link target lives in core/.
    # ${CMAKE_SOURCE_DIR}/core/src/system_w55mh32.c

    # core_cm3.c (V1.30, 2009) is intentionally NOT listed. The header
    # drivers/CMSIS/Device/WIZnet/W55MH32X/inc/core_cm3.h is V3.20
    # (2013), and the V3.x CMSIS standard moved every NVIC/SCB/SysTick/
    # intrinsic helper to "__STATIC_INLINE"
    # in the header — the .c file is no longer expected at link time.
    # Building V1.30 .c against V3.20 .h also trips a GCC 12+ assembler
    # error on STREXB/STREXH (source = destination register). The file
    # itself is kept on disk as a vendor archive; only the build entry
    # is removed. See design doc §11 and task #13.

    # SPL — always-on core peripherals
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/misc.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_rcc.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_gpio.c

    # SPL — optional peripherals
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_adc.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_bkp.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_can.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_crc.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_dac.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_dbgmcu.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_dma.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_exti.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_flash.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_i2c.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_iwdg.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_otp.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_pwr.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_rtc.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_sdio.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_spi.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_tim.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_trng.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_usart.c
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_wwdg.c
)

target_include_directories(w55mh32x_hal INTERFACE
    # ${CMAKE_SOURCE_DIR}/core/inc
    ${WIZ_SDK}/Libraries/W55MH32Lib/inc
    ${WIZ_SDK}/Libraries/W55MH32Lib/lib # wiz.h
    ${WIZ_SDK}/Libraries/CORE           # core_cm3.h
    ${WIZ_SDK}/Libraries/CMSIS/Include  # core_cmFunc.h, core_cmInstr.h
)

# USE_STDPERIPH_DRIVER  — required for w55mh32.h to pull in w55mh32_conf.h.
# W55MH32                — IntelliSense / external-tool discriminator only;
#                          the vendor header does not branch on it.
target_compile_definitions(w55mh32x_hal INTERFACE
    USE_STDPERIPH_DRIVER
    W55MH32
    W55MH32_XL
)

# Vendor-owned SPL driver triggers -Wparentheses on line 597
# ("if(GPIO_Remap == GPIO_Remap_FSMC1 | GPIO_Remap == GPIO_Remap_FSMC2)" —
# bitwise OR of comparison results without explicit grouping).
# Silence the warning at the file scope rather than patching vendor code.
# DIRECTORY ${CMAKE_SOURCE_DIR} is required because the executable that
# actually compiles this source lives in the root scope (CMake 3.18+
# scoped-source-properties semantics); without it the option would only
# apply in this subdirectory and the warning would persist.
set_source_files_properties(
    ${WIZ_SDK}/Libraries/W55MH32Lib/src/w55mh32_gpio.c
    DIRECTORY ${CMAKE_SOURCE_DIR}
    PROPERTIES COMPILE_OPTIONS "-Wno-parentheses"
)
