# Sources live in the SDK submodule; this file only points at them.
set(D ${WIZ_SDK}/ModuleDemo/SDIO/SDIO_SDCardFatfs)

add_executable(SDIO_SDCardFatfs
    # Bug in JTAG not allwing PB3 to turn on
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
    # ${D}/SYSTEM/fatfs/diskio.c
     ${CMAKE_CURRENT_LIST_DIR}/diskio.c # Replace __weak to __attribute__((weak))
    ${D}/SYSTEM/fatfs/ff.c

    # ${D}/SYSTEM/fatfs/option/cc932.c
    ${D}/SYSTEM/fatfs/option/cc936.c # This demo uses this
    # ${D}/SYSTEM/fatfs/option/cc949.c
    # ${D}/SYSTEM/fatfs/option/cc950.c
    # ${D}/SYSTEM/fatfs/option/ccsbcs.c
    # ${D}/SYSTEM/fatfs/option/syscall.c
    # ${D}/SYSTEM/fatfs/option/unicode.c
    ${D}/SYSTEM/sdio/sdio_test.c
    ${D}/SYSTEM/sdio/bsp_sdio_sdcard.c
)

target_include_directories(SDIO_SDCardFatfs PRIVATE
    ${D}/USER            # demo's own w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
    ${D}/SYSTEM/fatfs
    ${D}/SYSTEM/sdio
)


make_hex(SDIO_SDCardFatfs)
