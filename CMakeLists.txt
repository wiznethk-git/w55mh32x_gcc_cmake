cmake_minimum_required(VERSION 3.25)

# Toolchain selection must precede project().
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/cmake/gcc-arm-none-eabi.cmake)

project(w55mh32x_vscode_basic
    LANGUAGES C CXX ASM
    VERSION   0.1.0
)

set(CMAKE_C_STANDARD   11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

message("Build type: ${CMAKE_BUILD_TYPE}")

# Set output directories for build artifacts to the build directory root
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Derive objcopy and size from the compiler path
get_filename_component(ARM_TOOLCHAIN_DIR "${CMAKE_C_COMPILER}" DIRECTORY)
set(CMAKE_OBJCOPY "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-objcopy")
set(CMAKE_SIZE   "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-size")

# Official WIZnet SDK (git submodule). Set before add_subdirectory()
# so cmake/w55mh32/CMakeLists.txt can use it too.
set(WIZ_SDK ${CMAKE_SOURCE_DIR}/lib/w55mh32-sdk)

# MCU / SPL bundle exposed as an INTERFACE library.
add_subdirectory(cmake/w55mh32)

# Set use Demo folder or not
option(W55MH32_BUILD_DEMOS "Add the SDK ModuleDemo targets under test/" OFF)

# Amend Settings here
if(W55MH32_BUILD_DEMOS)
    # ── Network settings for the WZTOE demos: edit here ──
    set(WIZ_MAC "")                     # e.g 02:01:01:01:01:01 , empty = keep each demo's own choice
    set(WIZ_NET_IP   "192.168.1.200")      # board IP (used when DHCP is off or fails)
    set(WIZ_NET_GW   "192.168.1.1")      # gateway
    set(WIZ_NET_SN   "255.255.255.0")   # subnet mask
    set(WIZ_NET_DNS  "8.8.8.8")         # DNS server
    set(WIZ_NET_DHCP "")                # NETINFO_DHCP / NETINFO_STATIC, empty = keep each demo's own choice
    set(WIZ_PEER_IP  "10.0.1.238")      # your PC / test server, for the client demos

    add_subdirectory(test EXCLUDE_FROM_ALL)
else()
    # Application target — .elf is the canonical product, .hex/.bin produced post-build.
    set(TARGET ${PROJECT_NAME}.elf)

    # Application sources are listed explicitly so adding/removing a file
    # always triggers a CMake reconfigure and nothing unintended sneaks in.
    set(CORE_SRC
        ${CMAKE_SOURCE_DIR}/core/src/main.c
        ${CMAKE_SOURCE_DIR}/core/src/system_w55mh32.c
        ${CMAKE_SOURCE_DIR}/core/src/w55mh32_it.c
        ${CMAKE_SOURCE_DIR}/core/src/w55mh32_msp.c
        ${CMAKE_SOURCE_DIR}/core/src/syscalls.c   # newlib syscall stubs
        ${CMAKE_SOURCE_DIR}/core/src/sysmem.c     # newlib heap (_sbrk)
    )

    # ===== Extra Sources =====
    # HTTP server example (ported from ModuleDemo/WZTOE/9.HTTP_Server).
    # Board support helpers taken from the demo:
    set(BSP_SRC
        ${CMAKE_SOURCE_DIR}/core/bsp/bsp_rcc.c     # 216 MHz clock
        ${CMAKE_SOURCE_DIR}/core/bsp/bsp_uart.c    # USART1 + _write() for printf
        ${CMAKE_SOURCE_DIR}/core/bsp/delay.c
    )
    set(IOLIB_SRC
        ${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c
        ${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c
    )

    add_executable(${TARGET}
        ${CORE_SRC}
        ${WIZ_SDK}/Libraries/CORE/startup_w55mh32_gcc.s

        # Additional source
        ${BSP_SRC}
        ${IOLIB_SRC}
    )

    target_include_directories(${TARGET} PRIVATE
        ${CMAKE_SOURCE_DIR}/core/inc

        # Additional Directories
        ${CMAKE_SOURCE_DIR}/core/bsp
        ${CMAKE_SOURCE_DIR}/core/httpServer
        ${WIZ_SDK}/Libraries/ioLibrary/Ethernet
        ${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP
    )

    target_link_libraries(${TARGET} PRIVATE w55mh32x_hal)

    # ==== Additional Libaries =====
    # Prebuilt vendor libraries (no source is shipped):
    #  - w55mh32_toe.lib : TCP/IP offload engine driver (wiz_toe_init, WIZCHIP_READ/WRITE,
    #                      wiz_send_data, ...). Built by Keil, but it is a standard ARM ELF
    #                      archive, so GNU ld can link it.
    #  - w55mh32_gnu10.a : WIZ_RCC_PLLConfig() used by core/bsp/bsp_rcc.c for 216 MHz.
    target_link_libraries(${TARGET} PRIVATE
        ${WIZ_SDK}/Libraries/W55MH32Lib/lib/w55mh32_toe.lib
        ${WIZ_SDK}/Libraries/W55MH32Lib/lib/w55mh32_gnu10.a
    )

    target_link_options(${TARGET} PRIVATE
        -T${CMAKE_SOURCE_DIR}/w55mh32x_flash.ld
        -Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map
        -Wl,--gc-sections
        --specs=nano.specs
        # --specs=nosys.specs intentionally omitted: syscalls.c + sysmem.c
        # provide explicit weak stubs for _close/_lseek/_read/_write/_isatty/
        # _fstat/_getpid/_kill/_exit/_sbrk. Pulling in libnosys here would
        # supply strong duplicates that override _sbrk's heap/stack
        # collision guard.
        # Cortex-M3 is bare-metal without an MMU, so the RAM LOAD segment is
        # legitimately RWX. GCC 12+ flags this even though the .data copy
        # pattern in startup_w55mh32.s makes it intentional — silence the
        # spurious warning.
        -Wl,--no-warn-rwx-segments
    )

    set_target_properties(${TARGET} PROPERTIES
        LINK_DEPENDS ${CMAKE_SOURCE_DIR}/w55mh32x_flash.ld)   # relink when the .ld changes

    # Post-build: emit hex + bin and print a size summary so each build
    # surfaces flash / SRAM usage immediately.
    add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${TARGET}> ${PROJECT_NAME}.hex
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TARGET}> ${PROJECT_NAME}.bin
        COMMAND ${CMAKE_SIZE}    $<TARGET_FILE:${TARGET}>
        VERBATIM
    )

endif()


