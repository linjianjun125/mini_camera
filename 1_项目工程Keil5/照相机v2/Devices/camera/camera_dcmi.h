#ifndef __CAMERA_DCMI_H
#define __CAMERA_DCMI_H

#include "sys.h"
#include "sys.h"


#define CAMERA_DCMI_ENABLE()            do{	ConfigRCC_GPIOA_EN();ConfigRCC_GPIOB_EN();\
											ConfigRCC_GPIOC_EN();ConfigRCC_GPIOD_EN();\
											ConfigRCC_GPIOE_EN();SYS_RCC_DCMI_EN();}while(0)

#define CAMERA_DCMI_HSYNC_GPIO         	GPIOA
#define CAMERA_DCMI_VSYNC_GPIO         	GPIOB
#define CAMERA_DCMI_PCLK_GPIO         	GPIOA
#define CAMERA_DCMI_D0_GPIO            	GPIOC
#define CAMERA_DCMI_D1_GPIO            	GPIOC
#define CAMERA_DCMI_D2_GPIO            	GPIOE
#define CAMERA_DCMI_D3_GPIO            	GPIOE
#define CAMERA_DCMI_D4_GPIO            	GPIOE
#define CAMERA_DCMI_D5_GPIO           	GPIOD
#define CAMERA_DCMI_D6_GPIO            	GPIOE
#define CAMERA_DCMI_D7_GPIO            	GPIOE

#define CAMERA_DCMI_HSYNC_PIN           ConfigIO_Pin4
#define CAMERA_DCMI_VSYNC_PIN           ConfigIO_Pin7
#define CAMERA_DCMI_PCLK_PIN            ConfigIO_Pin6
#define CAMERA_DCMI_D0_PIN            	ConfigIO_Pin6
#define CAMERA_DCMI_D1_PIN            	ConfigIO_Pin7
#define CAMERA_DCMI_D2_PIN            	ConfigIO_Pin0
#define CAMERA_DCMI_D3_PIN            	ConfigIO_Pin1
#define CAMERA_DCMI_D4_PIN            	ConfigIO_Pin4
#define CAMERA_DCMI_D5_PIN            	ConfigIO_Pin3
#define CAMERA_DCMI_D6_PIN            	ConfigIO_Pin5
#define CAMERA_DCMI_D7_PIN            	ConfigIO_Pin6

#define CAMERA_DCMI_HSYNC_AF           13
#define CAMERA_DCMI_VSYNC_AF           13
#define CAMERA_DCMI_PCLK_AF            13
#define CAMERA_DCMI_D0_AF            	13
#define CAMERA_DCMI_D1_AF            	13
#define CAMERA_DCMI_D2_AF            	13
#define CAMERA_DCMI_D3_AF            	13
#define CAMERA_DCMI_D4_AF            	13
#define CAMERA_DCMI_D5_AF           	13
#define CAMERA_DCMI_D6_AF            	13
#define CAMERA_DCMI_D7_AF           	13











void camera_dcmi_init(void);
void camera_dcmi_start(void);
void camera_dcmi_stop(void);
extern void (*camera_dcmi_callback)(void);	/* DCMI_DMA中断服务函数,接收回调函数指针*/

#endif





















