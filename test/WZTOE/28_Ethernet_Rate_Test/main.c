/**
******************************************************************************
* @file    			main.c
* @version 			V1.0
* @date    			2024-08-21
* @brief 		    Main function entry
*
* @company  		WIZnet
* @website  		https://wiznet.io/
* @gitee            https://gitee.com/wiznet-hk
* @github           https://github.com/Wiznet/
******************************************************************************
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "wizchip_conf.h"
#include "wiz_interface.h"
#include "bsp_tim.h"
#include "bsp_uart.h"
#include "bsp_rcc.h"
#include "delay.h"
#include "jperf.h"

/* 1: use the chip's built-in MAC, 0: use WIZ_MAC (set WIZ_MAC in the root CMakeLists.txt) */
#ifdef WIZ_MAC
#define DEFAULT_MAC_EN 0
#else
#define DEFAULT_MAC_EN 1
#endif

/* Network settings: set them in the root CMakeLists.txt (WIZ_*).
 * The values below are this demo's own defaults, used when a root value is empty. */
#ifndef WIZ_MAC
#define WIZ_MAC      0x00, 0x08, 0xdc, 0x12, 0x22, 0x12
#endif
#ifndef WIZ_NET_IP
#define WIZ_NET_IP   192, 168, 1, 30
#endif
#ifndef WIZ_NET_GW
#define WIZ_NET_GW   192, 168, 1, 1
#endif
#ifndef WIZ_NET_SN
#define WIZ_NET_SN   255, 255, 255, 0
#endif
#ifndef WIZ_NET_DNS
#define WIZ_NET_DNS  8, 8, 8, 8
#endif
#ifndef WIZ_NET_DHCP
#define WIZ_NET_DHCP NETINFO_DHCP
#endif
#ifndef WIZ_PEER_IP   /* your PC / test server */
#define WIZ_PEER_IP  192, 168, 1, 20
#endif

#define SOCKET_ID             0
#define ETHERNET_BUF_MAX_SIZE (1024 * 2)

/* network information */
wiz_NetInfo default_net_info = {
    .mac  = {WIZ_MAC},
    .ip   = {WIZ_NET_IP},
    .gw   = {WIZ_NET_GW},
    .sn   = {WIZ_NET_SN},
    .dns  = {WIZ_NET_DNS},
    .dhcp = WIZ_NET_DHCP
};

uint8_t  ethernet_buf[ETHERNET_BUF_MAX_SIZE] = {0};
uint8_t  dest_ip[4]                          = {WIZ_PEER_IP};
uint16_t dest_port                           = 8080;
uint8_t  tx_size[_WIZCHIP_SOCK_NUM_]         = {16, 0, 0, 0, 0, 0, 0, 0};
uint8_t  rx_size[_WIZCHIP_SOCK_NUM_]         = {16, 0, 0, 0, 0, 0, 0, 0};


int main(void)
{
    /* hardware initialization */
	  rcc_clk_config();
    delay_init();

    console_usart_init(115200);

    tim3_init();

    printf("%s Ethernet Rate Test example\r\n", _WIZCHIP_ID_);

    /* wiztoe init */
    wiz_toe_init();
#if DEFAULT_MAC_EN == 1
    getSHAR(default_net_info.mac);
#endif

    wiz_phy_link_check();

    network_init(ethernet_buf, &default_net_info);

    /* populate the send content array */
    for (uint16_t i = 0; i < ETHERNET_BUF_MAX_SIZE; i++)
    {
        ethernet_buf[i] = 65 + i % 26;
    }
    /* Set socket0 send and receive cache to 16KB */
    wizchip_init(tx_size, rx_size);
    while (1)
    {
        do_jperf(SOCKET_ID, ethernet_buf, dest_ip, dest_port);
    }
}
