#include "led.h"



void led_init(void)
{
	/*!< RCC 使能 >!*/
	LCD_RCC_ENABLE();

	/*!< GPIO初始化 >!*/
	config_gpio_init(LED0_GPIO, LED0_PIN, 1, 0, 2, 1);
	config_gpio_init(LED1_GPIO, LED1_PIN, 1, 0, 2, 1);
	
	Led0(1);
	Led1(1);
}

