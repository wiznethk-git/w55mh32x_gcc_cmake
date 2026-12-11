# Generated from the Keil project: ModuleDemo/WZTOE/35.RTTHREAD+UDP/Nano/USER/TEST.uvprojx
# Sources live in the SDK submodule; this file only points at them.
set(D "${WIZ_SDK}/ModuleDemo/WZTOE/35.RTTHREAD+UDP/Nano")

add_executable(WZTOE_35_RTTHREAD_UDP
    "${D}/rt-thread/bsp/board.c"
    "${D}/USER/src/bsp_rcc.c"
    "${D}/USER/src/bsp_tim.c"
    "${D}/USER/src/bsp_uart.c"
    "${D}/USER/src/loopback.c"
    "${CMAKE_CURRENT_LIST_DIR}/main.c"   # local copy of the SDK main.c: edit network settings / IPs / ports here
    "${D}/USER/src/system_w55mh32.c"
    "${D}/USER/src/w55mh32_it.c"
    "${D}/USER/src/wiz_interface.c"
    "${D}/rt-thread/src/clock.c"
    "${D}/rt-thread/src/components.c"
    "${D}/rt-thread/src/cpu.c"
    "${D}/rt-thread/src/idle.c"
    "${D}/rt-thread/src/ipc.c"
    "${D}/rt-thread/src/irq.c"
    "${D}/rt-thread/src/kservice.c"
    "${D}/rt-thread/src/mem.c"
    "${D}/rt-thread/src/memheap.c"
    "${D}/rt-thread/src/mempool.c"
    "${D}/rt-thread/src/object.c"
    "${D}/rt-thread/src/scheduler.c"
    "${D}/rt-thread/src/slab.c"
    "${D}/rt-thread/src/thread.c"
    "${D}/rt-thread/src/timer.c"
    "${D}/rt-thread/libcpu/arm/cortex-m3/cpuport.c"
    "${D}/rt-thread/libcpu/arm/cortex-m3/context_gcc.S"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/socket.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet/wizchip_conf.c"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP/dhcp.c"
)

target_include_directories(WZTOE_35_RTTHREAD_UDP PRIVATE
    "${D}/USER/src"
    "${D}/rt-thread/include/libc"
    "${D}/rt-thread/include"
    "${D}/rt-thread/bsp"
    "${D}/rt-thread/components/finsh"
    "${D}/USER/inc"
    "${WIZ_SDK}/Libraries/ioLibrary/Ethernet"
    "${WIZ_SDK}/Libraries/ioLibrary/Internet/DHCP"
)

# From the Keil project "Define" field (USE_STDPERIPH_DRIVER/W55MH32_XL come from w55mh32x_hal)
target_compile_definitions(WZTOE_35_RTTHREAD_UDP PRIVATE
    "RTE_USING_FINSH"
)

make_hex(WZTOE_35_RTTHREAD_UDP
    STARTUP       ${CMAKE_SOURCE_DIR}/test/RTTHREAD/startup_w55mh32.s   # bl entry (RT-Thread starts before main)
    LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/test/RTTHREAD/w55mh32.ld           # FSymTab / VSymTab / .rti_fn tables
)
