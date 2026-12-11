# RT-Thread Nano 3.1.5 demo: FinSH shell on USART1.
set(D   ${WIZ_SDK}/ModuleDemo/RTTHREAD/Nano)
set(RTT ${D}/rt-thread)

add_executable(RTTHREAD
    ${D}/USER/main.c
    ${D}/USER/w55mh32_it.c                       # PendSV/SysTick/HardFault already #if 0'd out
    ${D}/USER/system_w55mh32.c
    ${D}/SYSTEM/delay/delay.c

    # RT-Thread kernel
    ${RTT}/src/clock.c      ${RTT}/src/components.c ${RTT}/src/cpu.c     ${RTT}/src/idle.c
    ${RTT}/src/ipc.c        ${RTT}/src/irq.c        ${RTT}/src/kservice.c ${RTT}/src/mem.c
    ${RTT}/src/memheap.c    ${RTT}/src/mempool.c    ${RTT}/src/object.c  ${RTT}/src/scheduler.c
    ${RTT}/src/slab.c       ${RTT}/src/thread.c     ${RTT}/src/timer.c
    ${RTT}/bsp/board.c                           # SysTick_Handler, heap, rt_hw_board_init
    ${RTT}/libcpu/arm/cortex-m3/cpuport.c
    ${RTT}/libcpu/arm/cortex-m3/context_gcc.S    # Keil project uses context_rvds.S

    # FinSH shell
    ${RTT}/components/finsh/cmd.c
    ${RTT}/components/finsh/finsh_port.c
    ${RTT}/components/finsh/msh.c
    ${RTT}/components/finsh/shell.c
)

target_include_directories(RTTHREAD PRIVATE
    ${D}/USER
    ${D}/SYSTEM/delay
    ${RTT}/include
    ${RTT}/include/libc
    ${RTT}/bsp                                   # rtconfig.h
    ${RTT}/components/finsh
)

# rtconfig.h only enables FinSH for Keil (__CC_ARM). "NAME=" gives an EMPTY define,
# matching finsh_config.h's "#define RT_USING_FINSH" (avoids a "redefined" warning).
target_compile_definitions(RTTHREAD PRIVATE RT_USING_FINSH=)

make_hex(RTTHREAD
    NO_KEIL_RETARGET                                          # no fputc here: rt_kprintf writes USART1 directly
    STARTUP       ${CMAKE_CURRENT_LIST_DIR}/startup_w55mh32.s
    LINKER_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/w55mh32.ld
)
