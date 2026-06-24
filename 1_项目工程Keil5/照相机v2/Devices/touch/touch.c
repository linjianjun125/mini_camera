#include "touch.h"
#include "touch_iic.h"
#include "../../devices/lcdmcu/lcdmcu.h"
#include "../../system/delay.h"
#include "../../system/debug.h"
#include <string.h>


uint8_t lcd_touch_init(void)
{
    uint8_t id[4];
    uint8_t data;
     
    LCD_TOUCH_ENABLE();
    config_gpio_init(LCD_TOUCH_RST_GPIO, LCD_TOUCH_RST_PIN, 1, 0, 2, 1);
    config_gpio_init(LCD_TOUCH_INT_GPIO, LCD_TOUCH_INT_PIN, 0, 0, 2, 1);

    // 设置IIC地址 0x28/0x29                               
    lcd_touch_int_write(1);                              
    lcd_touch_res_write(0);                                          
    sys_delay_ms(10);
    lcd_touch_res_write(1);                                         
    sys_delay_ms(10);
	
    config_gpio_init(LCD_TOUCH_INT_GPIO, LCD_TOUCH_INT_PIN, 0, 0, 2, 0);
    // 初始化iic
    lcd_touch_iic_init();   

    sys_delay_ms(100);
	memset(id, 0, 4);
    lcd_touch_read_reg(TOUCH_PID_REG, id, 4);       // 读取产品ID
    //printf("触摸屏id:%s\n", id);
	if(strcmp((char*)id, "911") == 0)
	{
		printf("[info] 触摸屏初始化成功\n");
	}

    data =  0X02;
    lcd_touch_write_reg(TOUCH_CTRL_REG, &data, 1);   // 软复位GT9XXX
    sys_delay_ms(10);
    
    data = 0x00;
    lcd_touch_write_reg(TOUCH_CTRL_REG, &data, 1);   // 进入读坐标状态
    return 0;
}




bool lcd_touch_scan(uint16_t* x, uint16_t* y)
{
    uint8_t data;
    uint8_t k;
    uint8_t buff[4];

    lcd_touch_read_reg(TOUCH_GSTID_REG, &data, 1);// 读取状态寄存器
    if ((data & 0x80) && (data & 0xf) <= 5)	// 有触摸
    {
        k = 0;
        lcd_touch_write_reg(TOUCH_GSTID_REG, &k, 1);
		
		if ((data & 0xF) && (data & 0xf) <= 5) // 数据有效
		{
			lcd_touch_read_reg(TOUCH_POS1_REG, buff, 4);
			*x = ((uint16_t)buff[1] << 8) + buff[0];
			*y = ((uint16_t)buff[3] << 8) + buff[2];
			return true;
		}
		else
		{
			return false;
		}
    }
	else
	{
		return false;
	}
}















