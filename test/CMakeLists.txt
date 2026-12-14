# make_hex(TGT): everything a demo needs to become flashable firmware.
# Written once here; every demo calls it at the end of its own CMakeLists.txt.
function(make_hex TGT)
    # WIZTOE replacing 192.168.1.13 to 192,168,1,13
    string(REPLACE "." "," WIZ_NET_IP "${WIZ_NET_IP}")
    string(REPLACE "." "," WIZ_NET_GW "${WIZ_NET_GW}")
    string(REPLACE "." "," WIZ_NET_SN "${WIZ_NET_SN}")
    string(REPLACE "." "," WIZ_NET_DNS "${WIZ_NET_DNS}")
    string(REPLACE "." "," WIZ_PEER_IP "${WIZ_PEER_IP}")

    # MAC 00:08:dc:12:34:56 -> 0x00,0x08,0xdc,0x12,0x34,0x56 (hex needs the 0x prefix in C)
    if(NOT "${WIZ_MAC}" STREQUAL "")
        string(REPLACE ":" ",0x" WIZ_MAC "0x${WIZ_MAC}")
    endif()
    foreach(v MAC NET_IP NET_GW NET_SN NET_DNS NET_DHCP PEER_IP)
        if(NOT "${WIZ_${v}}" STREQUAL "")
            target_compile_definitions(${TGT} PRIVATE "WIZ_${v}=${WIZ_${v}}")
        endif()
    endforeach()

    # Optional flags after the target name, e.g. make_hex(CRYPT NO_KEIL_RETARGET)
    cmake_parse_arguments(ARG "NO_KEIL_RETARGET" "LINKER_SCRIPT;STARTUP" "" ${ARGN})
    if(NOT ARG_LINKER_SCRIPT)
        set(ARG_LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/w55mh32x_flash.ld)   # default for normal demos
    endif()
    if(NOT ARG_STARTUP)
        set(ARG_STARTUP ${WIZ_SDK}/Libraries/CORE/startup_w55mh32_gcc.s)   # default, as before
    endif()

    # Name the output GPIO_IOOut.elf instead of just GPIO_IOOut
    set_target_properties(${TGT} PROPERTIES
        SUFFIX       ".elf"
        LINK_DEPENDS ${ARG_LINKER_SCRIPT})   # relink when the .ld changes

    # GCC startup + newlib stubs (the demo's own startup .s is Keil-only)
    target_sources(${TGT} PRIVATE
         ${ARG_STARTUP}
        ${CMAKE_SOURCE_DIR}/core/src/syscalls.c
        ${CMAKE_SOURCE_DIR}/core/src/sysmem.c
    )

    if(NOT ARG_NO_KEIL_RETARGET)        # skipped when the call says NO_KEIL_RETARGET
        target_sources(${TGT} PRIVATE ${CMAKE_SOURCE_DIR}/core/src/keil_to_gcc.c)
    endif()

    # Peripheral library + WIZnet prebuilt libs (unused ones cost nothing)
    target_link_libraries(${TGT} PRIVATE
        w55mh32x_hal
        ${WIZ_SDK}/Libraries/W55MH32Lib/lib/w55mh32_toe.lib
        ${WIZ_SDK}/Libraries/W55MH32Lib/lib/w55mh32_gnu10.a
    )

    # Same link settings as the core app
    target_link_options(${TGT} PRIVATE
        -T${ARG_LINKER_SCRIPT}
        -Wl,-Map=$<TARGET_FILE_DIR:${TGT}>/${TGT}.map
        -Wl,--gc-sections
        --specs=nano.specs
        -u _printf_float
        -Wl,--no-warn-rwx-segments
    )

    # After linking: .hex + .bin next to the .elf, then print sizes
    add_custom_command(TARGET ${TGT} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${TGT}> $<TARGET_FILE_DIR:${TGT}>/${TGT}.hex
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TGT}> $<TARGET_FILE_DIR:${TGT}>/${TGT}.bin
        COMMAND ${CMAKE_SIZE}    $<TARGET_FILE:${TGT}>
        VERBATIM
    )

endfunction()


# ── Demo list: one line per demo ─────────────────────────
add_subdirectory(ADC/ADC_AnalogWatchdog)
add_subdirectory(ADC/ADC_Double)
add_subdirectory(ADC/ADC_Single)
add_subdirectory(ADC/ADC_VrefintTemper)
add_subdirectory(BKP/BKP_Tamper)
add_subdirectory(BKP/BKP_BackupData)
add_subdirectory(CAN/CAN_Normal)
add_subdirectory(CAN/CAN_LoopBack)
add_subdirectory(CRC/CRC_DifferentCrcMode)
add_subdirectory(CRYPT)
add_subdirectory(DAC/DAC_OutAudio)
add_subdirectory(DAC/DAC_OutDMASineWave)
add_subdirectory(DAC/DAC_OutNoiseWave)
add_subdirectory(DAC/DAC_OutTriangleWave)
add_subdirectory(FLASH)
add_subdirectory(GPIO/GPIO_IOInput)
add_subdirectory(GPIO/GPIO_IOInput_Sram)
add_subdirectory(GPIO/GPIO_IOOut)
add_subdirectory(IAP/APP_Test)
add_subdirectory(IAP/IAP_Bootloader)
add_subdirectory(IIC/IIC_IntTransmit)
add_subdirectory(IIC/IIC_Software)
add_subdirectory(IIS/IIS_CS4344)
add_subdirectory(IIS/IIS_Dma)
add_subdirectory(IIS/IIS_Int)
add_subdirectory(IWDG/IWDG_Reset)
add_subdirectory(MCO/MCO_PllDiv)
add_subdirectory(MPU/MPU_Test)
add_subdirectory(OTP/OTP_WriteRead)
add_subdirectory(PWR/PWR_PVD)
add_subdirectory(PWR/PWR_Standby)
add_subdirectory(PWR/PWR_Stop)
add_subdirectory(RCC/RCC_HighFrequencyConfig)
add_subdirectory(RCC/RCC_HSIConfig)
add_subdirectory(RTC/RTC_Calendar)
add_subdirectory(RTC/RTC_LSICalib)
add_subdirectory(SDIO/SDIO_SDCardFatfs)
add_subdirectory(SPI/SPI_DMA)
add_subdirectory(SPI/SPI_Flash)
add_subdirectory(SPI/SPI_MasterSlaveDma)
add_subdirectory(TIM/TIM_Basic)
add_subdirectory(TIM/TIM_CalibrationLsi)
add_subdirectory(TIM/TIM_InputCapture)
add_subdirectory(TIM/TIM_OutPwm)
add_subdirectory(TIM/TIM_Tim9)
add_subdirectory(TIM/TIM_Touch)
add_subdirectory(TRNG/TRNG_IntTest)
add_subdirectory(TRNG/TRNG_PollingTest)
add_subdirectory(USART/USART_Asyn)
add_subdirectory(USART/USART_Irda)
add_subdirectory(USART/USART_LIN)
add_subdirectory(USART/USART_Rs485)
add_subdirectory(USART/USART_SmartCard)
add_subdirectory(USB/CompositeEquipmentHID&VCP)
add_subdirectory(USB/CompositeEquipmentMouse&Keyboard)
add_subdirectory(USB/CompositeEquipmentMSC&VCP)
add_subdirectory(USB/Device_Firmware_Upgrade)
add_subdirectory(USB/Multiple_Virtual_COM_Port)
add_subdirectory(USB/Mass_Storage)
add_subdirectory(USB/Keyboard)
add_subdirectory(USB/Printer)
add_subdirectory(USB/Virtual_COM_Port)
add_subdirectory(WWDG/WWDG_Int)
add_subdirectory(WWDG/WWDG_Reset)

# WZTOE (Ethernet) demos: leaves generated from each demo's Keil .uvprojx.
# Folder/target names are the SDK names made CMake-safe (no spaces, &, parentheses).
add_subdirectory(WZTOE/01_Network_Install)
add_subdirectory(WZTOE/02_DHCP)
add_subdirectory(WZTOE/03_TCP_Client)
add_subdirectory(WZTOE/04_TCP_Server)
add_subdirectory(WZTOE/05_UDP)
add_subdirectory(WZTOE/06_UDP_Multicast)
add_subdirectory(WZTOE/07_DNS)
add_subdirectory(WZTOE/08_HTTP_Client)
add_subdirectory(WZTOE/09_HTTP_Server)
add_subdirectory(WZTOE/10_SNTP)
add_subdirectory(WZTOE/11_SMTP)
add_subdirectory(WZTOE/12_NetBIOS)
add_subdirectory(WZTOE/13_UPnP)
add_subdirectory(WZTOE/14_TFTP)
add_subdirectory(WZTOE/15_SNMP)
add_subdirectory(WZTOE/16_PING)
add_subdirectory(WZTOE/17_ARP)
add_subdirectory(WZTOE/18_FTP_Server)
add_subdirectory(WZTOE/19_FTP_Client)
add_subdirectory(WZTOE/20_WOL)
add_subdirectory(WZTOE/21_PHY_Mode_Config)
add_subdirectory(WZTOE/22_MQTT_Aliyun)
add_subdirectory(WZTOE/23_MQTT_S_OneNET)
add_subdirectory(WZTOE/24_TCP_Client_Multi_Socket)
add_subdirectory(WZTOE/25_TCP_Server_Multi_Socket)
add_subdirectory(WZTOE/26_OTA_BOOT)
add_subdirectory(WZTOE/26_OTA_APP)
add_subdirectory(WZTOE/27_interrupt)
add_subdirectory(WZTOE/28_Ethernet_Rate_Test)
add_subdirectory(WZTOE/29_Modbus_TCP_Server)
add_subdirectory(WZTOE/30_HTTP_Server_NetBIOS)
add_subdirectory(WZTOE/31_Factory_Firmware)
add_subdirectory(WZTOE/32_TLS)
add_subdirectory(WZTOE/33_MQTTS_adafruit_io)
add_subdirectory(WZTOE/34_RTTHREAD_TCP)
add_subdirectory(WZTOE/35_RTTHREAD_UDP)
