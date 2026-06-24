#ifndef __UI_DRAW_H
#define __UI_DRAW_H

#include "sys.h"
#include "../misc/ui_area.h"

#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define SWAP(x, y)   \
					(y) = (x) + (y); \
					(x) = (y) - (x); \
					(y) = (y) - (x);
#define lcd_abs(a) ((a) >= 0 ? (a) : (-a))

// 颜色
#define COLOR_MAKE(r8, g8, b8) (((r8 >> 3) & (0x1F)) << 11 | ((g8 >> 2) & (0x3F)) << 5 | (b8 >> 3) & (0x1F))
typedef uint16_t ui_color_t;

// 绘画结构体
typedef struct ui_draw_dev_t
{
	void (*ui_draw_point)(int x, int y, ui_color_t color);
	void (*fill_color)(int x1, int y1, int x2, int y2, ui_color_t color);
	void (*fill_colors)(int x1, int y1, int x2, int y2, ui_color_t *color);
	void (*refresh_disp)(void);
	ui_color_t color;
    ui_area_t area;
} ui_draw_dev_t;
extern ui_draw_dev_t ui_draw_dev;


void ui_draw_dev_init(ui_draw_dev_t *draw_dev);
void ui_disp_refresh(ui_draw_dev_t *draw_dev);

#endif

