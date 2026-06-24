#include "ui_draw.h"

ui_draw_dev_t ui_draw_dev;



/*
 * @brief  初始化绘画结构体
 * @param  draw_dev：初始化参数
 * @return 无
 */
void ui_draw_dev_init(ui_draw_dev_t *draw_dev)
{
	if(draw_dev->ui_draw_point == NULL || draw_dev->fill_color == NULL || draw_dev->fill_colors == NULL)
	{
		printf("[error] ui_draw_dev_init 初始化参数错误\n");
		return;
	}
	ui_draw_dev.color = draw_dev->color;
	ui_draw_dev.ui_draw_point = draw_dev->ui_draw_point;
	ui_draw_dev.fill_color = draw_dev->fill_color;
	ui_draw_dev.fill_colors = draw_dev->fill_colors;
	ui_draw_dev.refresh_disp = draw_dev->refresh_disp;
	area_copy(&ui_draw_dev.area, &draw_dev->area);
}

/*
 * @brief  刷新显示
 * @param  draw_dev：绘画结构体
 * @return 无
 */
void ui_disp_refresh(ui_draw_dev_t *draw_dev)
{
	if(draw_dev->refresh_disp != NULL)
	{
		draw_dev->refresh_disp();
	}
}



