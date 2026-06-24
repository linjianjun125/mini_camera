#include "../system/sys.h"
#include "../system/debug.h"
#include "../system/delay.h"
#include "../middle/malloc/malloc.h"
#include "../middle/fonts/fonts.h"
#include "../middle/fatfs/ff.h"
#include "../middle/fatfs/ex/ff_extend.h"
#include "../middle/linklist/linkList.h"
#include "../devices/mpu/mpu.h"
#include "../devices/lcdmcu/lcdmcu.h"
#include "../devices/led/led.h"
#include "../devices/rng/rng.h"
#include "../devices/touch/touch.h"
#include "../devices/sdmmc/sdmmc_sdcard.h"
#include "../devices/nor_flash/norflash.h"
#include "../devices/camera/camera.h"
#include "../devices/camera/camera_ov5640.h"
#include "../devices/rtc/rtc.h"
#include "freertos_task.h"
#include "ui.h"


FATFS fs_sd; 	
int main(void)
{
	config_nvic_priority_group(2);			// 初始化--NVIC分组
	config_stm32_clock_init(160, 5, 2, 4); 	// 初始化--系统时钟400Mhz
	sys_delay_init(400);					// 初始化--延时
	sys_debug_init(100, 115200);			// 初始化--调试串口
	mpu_memory_protection();				// 初始化--保护相关存储区域
	my_mem_init(0);							// 初始化--内存分配
	
	rng_init();								// 初始化--硬件随机数
	lcdmcu_init();							// 初始化--LCD
	lcd_touch_init(); 						// 初始化--LCD触摸
	camera_init();							// 初始化--摄像头
	rtc_init();
	
	norflash_init(); 						// 初始化--norflash
	sd_init();		 						// 初始化--SD卡
	f_mount(&fs_sd, "0:", 1);				/*!< 挂载sd卡 >!*/
	fonts_init();							/*!< 初始化字库 >!*/
	
	freertos_task();
}









