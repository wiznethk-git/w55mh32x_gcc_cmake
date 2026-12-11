#include <stdio.h>
#include "bsp_rcc.h"
#include "w55mh32.h"

/* WIZ_RCC_PLLConfig() lives in the Keil-only w55mh32.lib, which GNU ld cannot
 * use (it needs the Keil symbol Lib$$Request$$armlib). Disassembly shows it is
 * a plain wrapper that forwards its 3 arguments to MH_RCC_PLLConfig(), and that
 * function IS available for GCC in drivers/W55MH32X_Driver/lib/w55mh32_gnu10.a. */
uint32_t MH_RCC_PLLConfig(uint32_t RCC_PLLSource, uint32_t RCC_PLLMul, uint8_t Latency);
#define WIZ_RCC_PLLConfig MH_RCC_PLLConfig

void rcc_clk_config(void)
{
    RCC_DeInit();

    RCC_HSEConfig(RCC_HSE_ON);
    while (RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET);

    RCC_PLLCmd(DISABLE);
    WIZ_RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_27, 1);//CLK=8*27=216MHz

    RCC_PLLCmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);

    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);

    RCC_HCLKConfig(RCC_SYSCLK_Div1);
    RCC_PCLK1Config(RCC_HCLK_Div2);
    RCC_PCLK2Config(RCC_HCLK_Div1);

    RCC_LSICmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET);
    RCC_HSICmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_HSIRDY) == RESET);
}
