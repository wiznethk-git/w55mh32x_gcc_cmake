set(D ${WIZ_SDK}/ModuleDemo/IAP/IAP_Bootloader)

add_executable(IAP_Bootloader
    ${CMAKE_CURRENT_LIST_DIR}/main.c        # fixed: no Keil at(), checks USART_RX_BUF by name
    ${CMAKE_CURRENT_LIST_DIR}/iap.c         # fixed: __set_MSP instead of Keil __asm
    ${D}/SYSTEM/key/key.c                   # SDK keys (PC13 / PA0) — swap for web PG6 version later
    ${D}/USER/w55mh32_it.c
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c
)

target_include_directories(IAP_Bootloader PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}               # YOUR iap.h (FLASH_APP1_ADDR 0x08010000)
    ${D}/USER                               # w55mh32_conf.h, w55mh32_it.h
    ${D}/SYSTEM/delay
    ${D}/SYSTEM/key                         # SDK key.h
    # NOT ${D}/SYSTEM/iap → the SDK's iap.h (0x08008000) must never be found
)

make_hex(IAP_Bootloader LINKER_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/w55mh32x_flash_boot.ld)
