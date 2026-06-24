#include "transfer_data.h"
#include "usbd_core.h"
#include "usbd_desc.h"
#include "usbd_msc.h"
#include "usbd_storage.h"
#include "usbd_conf.h"
USBD_HandleTypeDef USBD_Device;             /* USB Device 处理结构体 */
extern volatile uint8_t g_usb_state_reg;    /* USB状态 */
extern volatile uint8_t g_device_state;     /* USB连接情况 0,没有连接; 1,已经连接;*/


void transfer_data_init(void)
{
	USBD_Init(&USBD_Device, &MSC_Desc, 0);                         		/* 初始化USB */
    USBD_RegisterClass(&USBD_Device, USBD_MSC_CLASS);                   /* 添加MSC类 */
    USBD_MSC_RegisterStorage(&USBD_Device, &USBD_DISK_fops);            /* 为MSC类添加回调函数 */
	sys_delay_ms(200);
}

void transfer_start(void)
{
	USBD_Start(&USBD_Device);
}


void transfer_close(void)
{
	USBD_Stop(&USBD_Device);
}


uint8_t transfer_status(void)
{
	return g_device_state;
}




