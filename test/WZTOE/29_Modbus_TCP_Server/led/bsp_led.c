#include "w55mh32.h"
#include "bsp_led.h"
#include <stdio.h>

// Define your GPIO here
#define GPIO_PIN    GPIO_Pin_14
#define GPIO_PORT   GPIOD
#define GPIO_CLK    RCC_APB2Periph_GPIOD

void user_led_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(GPIO_CLK, ENABLE);
    /* Configure RSTn pin */
    GPIO_InitStructure.GPIO_Pin   = GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIO_PORT, &GPIO_InitStructure);

    GPIO_SetBits(GPIO_PORT, GPIO_PIN);
}

void set_user_led_status(uint32_t val)
{
    if (val)
    {
        GPIO_SetBits(GPIO_PORT, GPIO_PIN);
    }
    else
    {
        GPIO_ResetBits(GPIO_PORT, GPIO_PIN);
    }
}

int get_user_led_status(void)
{
    return GPIO_ReadOutputDataBit(GPIO_PORT, GPIO_PIN);
}
