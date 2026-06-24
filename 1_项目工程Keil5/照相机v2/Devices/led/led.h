#ifndef __LED_H
#define __LED_H	 

#include "sys.h"

/*!< ºê¶¨Òå >!*/
#define LCD_RCC_ENABLE()    do{ConfigRCC_GPIOC_EN();ConfigRCC_GPIOA_EN();}while(0)
#define LED0_GPIO           GPIOC
#define LED1_GPIO           GPIOA
#define LED2_GPIO           GPIOA
#define LED0_PIN            ConfigIO_Pin4
#define LED1_PIN            ConfigIO_Pin7



/*!< APIº¯Êý >!*/
void led_init(void);	 	
#define Led0(x)   config_gpio_set(LED0_GPIO, LED0_PIN, x)
#define Led1(x)   config_gpio_set(LED1_GPIO, LED1_PIN, x)


#endif

