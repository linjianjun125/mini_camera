#ifndef __LCDMCU_TOUCH_H
#define __LCDMCU_TOUCH_H

#include "sys.h"
#include "sys.h"



#define LCD_TOUCH_ENABLE()           do{ConfigRCC_GPIOB_EN(); }while(0)
#define LCD_TOUCH_RST_GPIO           GPIOB
#define LCD_TOUCH_INT_GPIO           GPIOB
#define LCD_TOUCH_RST_PIN            ConfigIO_Pin15
#define LCD_TOUCH_INT_PIN            ConfigIO_Pin14

#define lcd_touch_res_write(x)       config_gpio_set(LCD_TOUCH_RST_GPIO, LCD_TOUCH_RST_PIN, x)
#define lcd_touch_int_write(x)       config_gpio_set(LCD_TOUCH_INT_GPIO, LCD_TOUCH_INT_PIN, x)


// GT911触摸屏命令
#define TOUCH_CTRL_REG     	0X8040      // 控制寄存器
#define TOUCH_CFGS_REG     	0X8047      // 配置起始地址寄存器
#define TOUCH_CHECK_REG    	0X80FF      // 校验和寄存器
#define TOUCH_PID_REG      	0X8140      // 产品ID寄存器
#define TOUCH_GSTID_REG    	0X814E      // 当前检测到的触摸情况
#define TOUCH_POS1_REG      0X8150      // 第一个触摸点数据地址
#define TOUCH_POS2_REG      0X8158      // 第二个触摸点数据地址
#define TOUCH_POS3_REG      0X8160      // 第三个触摸点数据地址
#define TOUCH_POS4_REG      0X8168      // 第四个触摸点数据地址
#define TOUCH_POS5_REG      0X8170      // 第五个触摸点数据地址


uint8_t lcd_touch_init(void);
bool lcd_touch_scan(uint16_t* x, uint16_t* y);


#endif
