#include "lcdmcu.h"
#include "lcdmcu_fmc.h"
#include "../../system/delay.h"
#include "../../system/sys.h"

#if (LCDMCU_USE_MODE == LCDMCU_USE_BUFFER)
uint16_t lcdmcu_buff[LCDMCU_Width*LCDMCU_Height] 	__attribute__((at(0x30000000)));
#endif

_lcd_dev lcdmcu_dev;


void lcdmcu_init(void)
{
	LCDMCU_GPIO_ENABLE();
	
	config_gpio_init(LCDMCU_RES_GPIO, LCDMCU_RES_PIN, 1, 0, 2, 1);
	config_gpio_init(LCDMCU_BLK_GPIO, LCDMCU_BLK_PIN, 1, 0, 2, 1);
	lcdmcu_blk_set(1);
	
	lcdmcu_res_set(1);
	sys_delay_ms(100);
	lcdmcu_res_set(0);
	sys_delay_ms(200);
	lcdmcu_res_set(1);
	sys_delay_ms(100);
	
	lcdmcu_fmc_init();
	
#if (LCDMCU_USE_MODE == LCDMCU_USE_BUFFER)
	lcdmcu_dev.buff = lcdmcu_buff;
#endif


	// 读取ID
	lcd_wr_reg(0X04);
	lcdmcu_dev.id = 0;
	lcdmcu_dev.id = lcd_rd_data();  
	lcdmcu_dev.id = lcd_rd_data();  
	lcdmcu_dev.id = lcd_rd_data();  
	lcdmcu_dev.id <<= 8;
	lcdmcu_dev.id |= lcd_rd_data();
	sys_delay_ms(5);               
	printf("%X\n", lcdmcu_dev.id);
    if (lcdmcu_dev.id == 0x8552)
    {
        printf("[info] lcd屏幕初始化成功\n");
    }
	else
	{
		
		 printf("[error] lcd屏幕初始化错误\n");
		// return ;
	}
	
	// 初始化
	lcd_ex_st7789_reginit();
	lcd_display_dir(LCDMCU_INIT_DIAPLAY_DIR); 
	lcdmcu_fill_color(0, 0, lcdmcu_dev.width-1, lcdmcu_dev.height-1, 0x0000);
	lcdmcu_refinsh_show();
}



/**********************************************************************************
                                    读写点函数(不使用buff)
************************************************************************************/
#if (LCDMCU_USE_MODE == LCDMCU_UNUSE_BUFFER)

uint16_t lcd_read_point(uint16_t x, uint16_t y)
{
    uint16_t r = 0, g = 0, b = 0;

    if (x >= lcdmcu_dev.width || y >= lcdmcu_dev.height)
		return 0;


    lcd_set_cursor(x, y);     
    lcd_wr_reg(0X2E); 
    r = lcd_rd_data(); 

    r = lcd_rd_data(); 
    b = lcd_rd_data();
    g = r & 0XFF; 
    g <<= 8;
    return (((r >> 11) << 11) | ((g >> 10) << 5) | (b >> 11)); 
}

void lcdmcu_draw_point(int x, int y, uint16_t color)
{    
	lcd_set_cursor(x, y); 
    lcd_wr_reg(0X2C);
    LCD->LCD_RAM = color;
}


void lcdmcu_fill_color(int sx, int sy, int ex, int ey, uint16_t color)
{
    uint16_t i, j;
    uint16_t xlen = 0;
    xlen = ex - sx + 1;
	
    for (i = sy; i <= ey; i++)
    {
        lcd_set_cursor(sx, i);
        lcd_wr_reg(0X2C);  

        for (j = 0; j < xlen; j++)
        {
            LCD->LCD_RAM = color;  
        }
    }
}


void lcdmcu_fill_colors(int sx, int sy, int ex, int ey, uint16_t *color)
{
    uint16_t i, j;
    uint16_t xlen = 0;
    
    xlen = ex - sx + 1;
    for (i = sy; i <= ey; i++)
    {
        lcd_set_cursor(sx, i);   /* 设置光标位置 */
        lcd_wr_reg(0X2C);    /* 开始写入GRAM */

        for (j = 0; j < xlen; j++)
        {
            LCD->LCD_RAM = *color;  
			color++;
        }
    }
}

void lcdmcu_refinsh_show(void)
{
	
}
#endif







/**********************************************************************************
                                     读写点函数(使用buff)
************************************************************************************/
#if (LCDMCU_USE_MODE == LCDMCU_USE_BUFFER)

uint16_t lcd_read_point(uint16_t x, uint16_t y)
{
	return lcdmcu_buff[y*lcdmcu_dev.width+x];
}

void lcdmcu_draw_point(int x, int y, uint16_t color)
{    
	lcdmcu_buff[y*lcdmcu_dev.width+x] = color;
}


void lcdmcu_fill_color(int sx, int sy, int ex, int ey, uint16_t color)
{
    uint16_t i, j;
    
    for (i = sy; i <= ey; i++)
    {
        for (j = sx; j <= ex; j++)
        {
			lcdmcu_buff[i * lcdmcu_dev.width + j] = color;
        }
    }
}


void lcdmcu_fill_colors(int sx, int sy, int ex, int ey, uint16_t *color)
{
    uint16_t i, j;
    
    for (i = sy; i <= ey; i++)
    {
        for (j = sx; j <= ex; j++)
        {
			lcdmcu_buff[i * lcdmcu_dev.width + j] = *color;
			color++;
        }
    }
}

void lcdmcu_refinsh_show(void)
{
    uint16_t i, j;
    uint16_t *color = lcdmcu_buff;
    
    for (i = 0; i <= lcdmcu_dev.height; i++)
    {
        lcd_set_cursor(0, i);   /* 设置光标位置 */
        lcd_wr_reg(0X2C);    /* 开始写入GRAM */

        for (j = 0; j < lcdmcu_dev.width; j++)
        {
            LCD->LCD_RAM = *color;  
			color++;
        }
    }
}

#endif






/**********************************************************************************
                                    lcd设置函数
************************************************************************************/
/**
 * @brief       LCD开启显示
 * @param       无
 * @retval      无
 */
void lcd_display_on(void)
{
	lcd_wr_reg(0X29);       //关闭显示
}

/**
 * @brief       LCD关闭显示
 * @param       无
 * @retval      无
 */
void lcd_display_off(void)
{
   lcd_wr_reg(0X28);
}

/**
 * @brief       设置光标位置
 * @param       x,y: 坐标
 * @retval      无
 */
void lcd_set_cursor(uint16_t x, uint16_t y)
{
	lcd_wr_reg(0X2A);
	lcd_wr_data(x >> 8);
	lcd_wr_data(x & 0XFF);
	
	lcd_wr_reg(0x2B);
	lcd_wr_data(y >> 8);
	lcd_wr_data(y & 0XFF);
}


/**
 * @brief       设置LCD的自动扫描方向
 * @param       dir:0~7
 * @retval      无
 */
void lcd_scan_dir(uint8_t dir)
{
    uint16_t regval = 0;
    uint16_t temp;

    if (lcdmcu_dev.dir == LCDMCU_DIR_HOR)
    {
        switch (dir)   /* 方向转换 */
        {
            case 0:dir = 6;break;
            case 1:dir = 7;break;
            case 2:dir = 4;break;
            case 3:dir = 5;break;
            case 4:dir = 1;break;
            case 5:dir = 0;break;
            case 6:dir = 3;break;
            case 7:dir = 2;break;
        }
    }
 
    /* 根据扫描方式 设置 0X36/0X3600 寄存器 bit 5,6,7 位的值 */
    switch (dir)
    {
        case L2R_U2D:/* 从左到右,从上到下 */
            regval |= (0 << 7) | (0 << 6) | (0 << 5);
            break;
        case L2R_D2U:/* 从左到右,从下到上 */
            regval |= (1 << 7) | (0 << 6) | (0 << 5);
            break;
        case R2L_U2D:/* 从右到左,从上到下 */
            regval |= (0 << 7) | (1 << 6) | (0 << 5);
            break;
        case R2L_D2U:/* 从右到左,从下到上 */
            regval |= (1 << 7) | (1 << 6) | (0 << 5);
            break;
        case U2D_L2R:/* 从上到下,从左到右 */
            regval |= (0 << 7) | (0 << 6) | (1 << 5);
            break;
        case U2D_R2L:/* 从上到下,从右到左 */
            regval |= (0 << 7) | (1 << 6) | (1 << 5);
            break;
        case D2U_L2R:/* 从下到上,从左到右 */
            regval |= (1 << 7) | (0 << 6) | (1 << 5);
            break;
        case D2U_R2L:/* 从下到上,从右到左 */
            regval |= (1 << 7) | (1 << 6) | (1 << 5);
            break;
    }
	
	regval |= 0X08;
	lcd_wr_reg(0X36);
	lcd_wr_data(regval);
	
	
	if (regval & 0X20)
	{
		if (lcdmcu_dev.width < lcdmcu_dev.height)   /* 交换X,Y */
		{
			temp = lcdmcu_dev.width;
			lcdmcu_dev.width = lcdmcu_dev.height;
			lcdmcu_dev.height = temp;
		}
	}
	else
	{
		if (lcdmcu_dev.width > lcdmcu_dev.height)   /* 交换X,Y */
		{
			temp = lcdmcu_dev.width;
			lcdmcu_dev.width = lcdmcu_dev.height;
			lcdmcu_dev.height = temp;
		}
	}

    /* 设置显示区域(开窗)大小 */
	lcd_wr_reg(0X2A);
	lcd_wr_data(0);
	lcd_wr_data(0);
	lcd_wr_data((lcdmcu_dev.width - 1) >> 8);
	lcd_wr_data((lcdmcu_dev.width - 1) & 0XFF);
	
	lcd_wr_reg(0x2B);
	lcd_wr_data(0);
	lcd_wr_data(0);
	lcd_wr_data((lcdmcu_dev.height - 1) >> 8);
	lcd_wr_data((lcdmcu_dev.height - 1) & 0XFF);
}


/**
 * @brief       SSD1963背光亮度设置函数
 * @param       pwm: 背光等级,0~100.越大越亮.
 * @retval      无
 */
void lcd_ssd_backlight_set(uint8_t pwm)
{
    lcd_wr_reg(0xBE);         /* 配置PWM输出 */
    lcd_wr_data(0x05);          /* 1设置PWM频率 */
    lcd_wr_data(pwm * 2.55);    /* 2设置PWM占空比 */
    lcd_wr_data(0x01);          /* 3设置C */
    lcd_wr_data(0xFF);          /* 4设置D */
    lcd_wr_data(0x00);          /* 5设置E */
    lcd_wr_data(0x00);          /* 6设置F */
}

/**
 * @brief       设置LCD显示方向
 * @param       dir:0,竖屏; 1,横屏
 * @retval      无
 */
void lcd_display_dir(uint8_t dir)
{
    lcdmcu_dev.dir = dir; 
    
    if (dir == 0)   /* 竖屏 */
    {
		lcdmcu_dev.width = 240;
		lcdmcu_dev.height = 320;
    }
    else            /* 横屏 */
    {
		lcdmcu_dev.width = 320;
		lcdmcu_dev.height = 240;
	}


    lcd_scan_dir(DFT_SCAN_DIR);
}


