#include "ui_disp.h"
#include "../../../middle/malloc/malloc.h"


ui_disp_t* default_disp;

/*
 * @brief  初始化显示器
 * @param  w, h：显示器的宽度和高度
 * @return 显示器
 */
ui_disp_t* ui_disp_init(int w, int h)
{
    ui_disp_t* disp = mymalloc( sizeof(ui_disp_t));
	
    if(disp == NULL) return NULL;
		
    default_disp = disp;

    disp->hor_res = w;
    disp->ver_res = h;
    disp->act_scr = NULL;

	return disp;
}

/*
 * @brief  获取显示器宽度
 * @param  无
 * @return 显示器宽度
 */
int ui_disp_get_width(void)
{
	return default_disp->hor_res;
}

/*
 * @brief  获取显示器高度
 * @param  无
 * @return 显示器高度
 */
int ui_disp_get_height(void)
{
	return default_disp->ver_res;
}

/*
 * @brief  显示器创建屏幕
 * @param  无
 * @return 屏幕对象
 */
ui_obj_t* ui_disp_creat_screen(void)
{
    ui_obj_t *obj = mymalloc( sizeof(ui_obj_t));
   	if(obj == NULL)
	{
		printf("[error] ui_disp_creat_screen 分配内存失败\n");
		return NULL;
	}
    memset(obj, 0x00, sizeof(ui_obj_t));

	// 设置对象位置
    obj->width = default_disp->hor_res;
    obj->height = default_disp->ver_res;
    obj->offx = 0;
    obj->offy = 0;
	
	// 设置对象属性
	ui_obj_style_init(obj);
	ui_obj_style_set_bg_color(obj,0xffff);
	ui_obj_set_draw(obj, ui_obj_style_draw_cb);
	
	// 设置屏幕
	obj->parent = NULL;
	obj->screen = obj;
	
    return obj;
}


/*
 * @brief  显示器设置活动屏幕
 * @param  无
 * @return 无
 */
void ui_disp_set_act_screen(ui_obj_t* disp_obj)
{
	if(disp_obj == NULL) return;
		
    default_disp->act_scr = disp_obj;
}

/*
 * @brief  显示器获取活动屏幕
 * @param  无
 * @return 活动屏幕
 */
ui_obj_t* ui_disp_get_act_screen(void)
{
    return default_disp->act_scr;
}

/*
 * @brief  显示器显示当前的活动屏幕
 * @param  无
 * @return 活动屏幕
 */
void ui_disp_draw_show_act_screen(void)
{
	if(default_disp->act_scr != NULL)
	{
		ui_obj_draw(default_disp->act_scr);
	}
	
    ui_disp_refresh(&ui_draw_dev);
}

/*
 * @brief  显示器显示对象
 * @param  obj：对象
 * @return 活动屏幕
 */
void ui_disp_draw_show_obj(ui_obj_t* obj)
{
	ui_obj_draw(obj);
    ui_disp_refresh(&ui_draw_dev);
}










