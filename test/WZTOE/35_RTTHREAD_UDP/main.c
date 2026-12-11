#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "w55mh32.h"
#include <rtthread.h>
#include "wizchip_conf.h"
#include "wiz_interface.h"
#include "loopback.h"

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

#define SOCKET_UDPC             0
#define SOCKET_UDPS              1
#define ETHERNET_BUF_MAX_SIZE (1024 * 2)

#define TASK_UDPC_PRIO     1
#define TASK_UDPC_STK_SIZE 1024
static rt_thread_t Task_UDPC_Handler = RT_NULL;
void               Task_UDPC(void *pvParameters);

#define TASK_UDPS_PRIO     1
#define TASK_UDPS_STK_SIZE 1024
static rt_thread_t Task_UDPS_Handler = RT_NULL;
void               Task_UDPS(void *pvParameters);

/* network information */
wiz_NetInfo default_net_info = {
    .mac  = {WIZ_MAC},
    .ip   = {WIZ_NET_IP},
    .gw   = {WIZ_NET_GW},
    .sn   = {WIZ_NET_SN},
    .dns  = {WIZ_NET_DNS},
    .dhcp = WIZ_NET_DHCP
};

//tcp client
uint8_t  dest_ip[4]                          = {WIZ_PEER_IP};
uint16_t dest_port                           = 8080;
uint8_t  tcpc_ethernet_buf[ETHERNET_BUF_MAX_SIZE] = {0};

//tcp server
uint16_t local_port = 8080;
uint8_t  tcps_ethernet_buf[ETHERNET_BUF_MAX_SIZE] = {0};
int main(void)
{
    while (1)
		{
			rt_thread_mdelay(1);
		}
}

int app_init(void)
{
		rt_kprintf("%s RTThread UDP example\n",_WIZCHIP_ID_);
		wiz_toe_init();
	  reg_wizchip_cris_cbfunc(rt_enter_critical,rt_exit_critical);
#if DEFAULT_MAC_EN == 1
    getSHAR(default_net_info.mac);
#endif

    wiz_phy_link_check();

    network_init(tcpc_ethernet_buf, &default_net_info);

    /* Enable keepalive,Parameter 2 is the keep alive time, with a unit of 5 seconds */
    setSn_KPALVTR(SOCKET_UDPC, 6); // 30s keepalive
	  setSn_KPALVTR(SOCKET_UDPS, 6); // 30s keepalive

	  Task_UDPC_Handler = rt_thread_create("Task TCP Client Handler", Task_UDPC, RT_NULL, TASK_UDPC_STK_SIZE, TASK_UDPC_PRIO, 20);
    Task_UDPS_Handler = rt_thread_create("Task TCP Server Handler", Task_UDPS, RT_NULL, TASK_UDPS_STK_SIZE, TASK_UDPS_PRIO, 20);
	  rt_thread_startup(Task_UDPC_Handler);
    rt_thread_startup(Task_UDPS_Handler);
	  return 0;
}
INIT_APP_EXPORT(app_init);

void Task_UDPC(void *parameter)
{
	  printf("UDP Client loopback\r\n");
	  printf("Only when the destination address and port number are consistent will it be returned.\r\n");
    while (1)
    {
			  loopback_udpc(SOCKET_UDPC, tcpc_ethernet_buf, dest_ip, dest_port);
        rt_thread_mdelay(1);
    }
}

void Task_UDPS(void *parameter)
{
	  printf("UDP Server loopback\r\n");
	  printf("Data from any source will be transmitted back.\r\n");
    while (1)
    {
			  loopback_udps(SOCKET_UDPS, tcps_ethernet_buf,local_port);
			  rt_thread_mdelay(1);
    }
}
