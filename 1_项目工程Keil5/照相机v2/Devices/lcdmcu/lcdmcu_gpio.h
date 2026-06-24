#ifndef __LCDMCU_GPIO_H
#define __LCDMCU_GPIO_H

#include "stm32h7_config.h"
#include "system_define.h"

/*!< RCC >!*/
#define LCDMCU_GPIO_ENABLE()       		do{SYS_RCC_GPIOB_EN();SYS_RCC_GPIOD_EN();}while(0)

/*!< GPIO >!*/
#define LCDMCU_BL_GPIO           GPIOB	// ±³¹â

/*!< PIN >!*/
#define LCDMCU_BL_PIN            SYS_PIN1

/*!< AFIO >!*/



#define lcdmcu_gpio_bl_write(x)      config_gpio_set(LCDMCU_BL_GPIO, LCDMCU_BL_PIN, x)


void lcdmcu_gpio_init(void);







#endif

