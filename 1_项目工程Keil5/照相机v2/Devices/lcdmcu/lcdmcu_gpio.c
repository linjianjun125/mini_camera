#include "lcdmcu_gpio.h"



void lcdmcu_gpio_init(void)
{

	/*!< RCC 使能 >!*/
    LCDMCU_GPIO_ENABLE();
	/*!< GPIO 初始化 >!*/
    config_gpio_init(LCDMCU_BL_GPIO, LCDMCU_BL_PIN, 1, 0, 2, 1);
	config_gpio_init(LCDMCU_CS_GPIO, LCDMCU_CS_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_WR_GPIO, LCDMCU_WR_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_RD_GPIO, LCDMCU_RD_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_RS_GPIO, LCDMCU_RS_PIN, 2, 0, 2, 1);
	/*!< AFIO 初始化 >!*/
	config_afio_init(LCDMCU_CS_GPIO, LCDMCU_CS_PIN, LCDMCU_CS_AF);
	config_afio_init(LCDMCU_WR_GPIO, LCDMCU_WR_PIN, LCDMCU_WR_AF);
	config_afio_init(LCDMCU_RD_GPIO, LCDMCU_RD_PIN, LCDMCU_RD_AF);
	config_afio_init(LCDMCU_RS_GPIO, LCDMCU_RS_PIN, LCDMCU_RS_AF);
}






