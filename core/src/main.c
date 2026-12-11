#include "main.h"
#include <stdio.h>
#include "bsp_rcc.h"
#include "bsp_uart.h"
#include "delay.h"
#include "wizchip_conf.h"   /* getSHAR, wizphy_getphylink, PHY_LINK_ON */
#include "w55mh32_wztoe.h"  /* wiz_toe_init */


/* EVB LED on PB0 (same pin as SDK GPIO_IOOut). PB0 needs no JTAG remap. */
static void led_init(void)
{
    GPIO_InitTypeDef gpio = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    gpio.GPIO_Pin   = GPIO_Pin_0;
    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gpio);
}

int main(void)
{
    uint8_t  mac[6];
    uint32_t count = 0;

    rcc_clk_config();               /* 216 MHz */
    delay_init();
    console_usart_init(115200);     /* printf -> USART1 PA9 */
    led_init();

    printf("\r\n%s GCC template\r\n", _WIZCHIP_ID_);
    ob_erase_test();                /* TEMP: exercises SetStrt; remove after test */

    wiz_toe_init();                 /* on-chip TCP/IP engine */
    getSHAR(mac);
    printf("MAC %02X:%02X:%02X:%02X:%02X:%02X\r\n",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    while (1)
    {
        GPIO_WriteBit(GPIOB, GPIO_Pin_0, (count & 1) ? Bit_SET : Bit_RESET);
        printf("tick %lu, link %s\r\n", (unsigned long)count++,
               wizphy_getphylink() == PHY_LINK_ON ? "UP" : "down");
        delay_ms(500);
    }
}
