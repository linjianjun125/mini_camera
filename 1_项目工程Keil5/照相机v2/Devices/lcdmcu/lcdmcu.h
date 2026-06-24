#ifndef __LCDMCU_H
#define __LCDMCU_H

#include "sys.h"
#include "sys.h"

/*< GPIO 定义 >*/
#define LCDMCU_GPIO_ENABLE()		do{ConfigRCC_GPIOB_EN();}while(0)
#define LCDMCU_BLK_GPIO            GPIOB
#define LCDMCU_RES_GPIO            GPIOB
#define LCDMCU_BLK_PIN             ConfigIO_Pin11
#define LCDMCU_RES_PIN             ConfigIO_Pin1


#define lcdmcu_blk_set(x)			config_gpio_set(LCDMCU_BLK_GPIO, LCDMCU_BLK_PIN, x)
#define lcdmcu_res_set(x)			config_gpio_set(LCDMCU_RES_GPIO, LCDMCU_RES_PIN, x)

/*< 扫描方向定义 >*/
#define L2R_U2D         0           // 从左到右,从上到下
#define L2R_D2U         1           // 从左到右,从下到上
#define R2L_U2D         2           // 从右到左,从上到下
#define R2L_D2U         3           // 从右到左,从下到上
#define U2D_L2R         4           // 从上到下,从左到右
#define U2D_R2L         5           // 从上到下,从右到左
#define D2U_L2R         6           // 从下到上,从左到右
#define D2U_R2L         7           // 从下到上,从右到左
#define DFT_SCAN_DIR    L2R_U2D     

/*< 显示方向定义 >*/
#define LCDMCU_DIR_VER	0
#define LCDMCU_DIR_HOR	1
#define LCDMCU_INIT_DIAPLAY_DIR			LCDMCU_DIR_VER

/*< 显示方向定义 >*/
#define LCDMCU_Height				(320)
#define LCDMCU_Width				(240)

/*< 是否使用BUFF >*/
#define LCDMCU_UNUSE_BUFFER			(1)
#define LCDMCU_USE_BUFFER			(2)
#define LCDMCU_USE_MODE				LCDMCU_USE_BUFFER

/*< LCD结构体 >*/
typedef struct
{
    uint16_t width;     // LCD 宽度
    uint16_t height;    // LCD 高度
    uint16_t id;        // LCD ID
    uint8_t dir;        // LCD 方向
#if (LCDMCU_USE_MODE == LCDMCU_USE_BUFFER)
	void* buff;
#endif
} _lcd_dev;
extern _lcd_dev lcdmcu_dev; 



void lcdmcu_init(void);
uint16_t lcd_read_point(uint16_t x, uint16_t y);
void lcdmcu_draw_point(int x, int y, uint16_t color);
void lcdmcu_fill_color(int sx, int sy, int ex, int ey, uint16_t color);
void lcdmcu_fill_colors(int sx, int sy, int ex, int ey, uint16_t *color);
void lcdmcu_refinsh_show(void);

void lcd_ex_st7789_reginit(void);			
void lcd_address_set(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2);
void lcd_set_cursor(uint16_t x,uint16_t y);
void lcd_display_dir(uint8_t dir);










#endif



