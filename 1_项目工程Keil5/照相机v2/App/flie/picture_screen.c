#include "picture_screen.h"
#include "../../system/debug.h"
#include "../../system/delay.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/fatfs/ff.h"
#include "../../middle/fatfs/ex/ff_extend.h"

ui_obj_t *picture_screen_obj;
screen_t picture_screen = 
{
	.init = pictureApp_init,
	.deinit = pictureApp_deinit,
	.screen_obj = &picture_screen_obj,
};
static ui_obj_t *picture_show_obj;
static void picture_show_draw_cb(ui_obj_t *obj);
static void picture_screen_exit_event(struct ui_event_t * e);
static void picture_screen_action_event(struct ui_event_t * e);

void pictureApp_init(void)
{
	/*!< 创建界面 >!*/
	picture_screen_obj = ui_disp_creat_screen();
	ui_obj_style_set_bg_color(picture_screen_obj,COLOR_MAKE(21, 21, 21));
	ui_obj_add_event(picture_screen_obj, picture_screen_action_event, UI_EVENT_GESTURE_RIGHT, NULL);
	ui_obj_add_event(picture_screen_obj, picture_screen_action_event, UI_EVENT_GESTURE_LEFT, NULL);
	ui_obj_add_event(picture_screen_obj, picture_screen_exit_event, UI_EVENT_GESTURE_TOP, NULL);
	ui_obj_add_event(picture_screen_obj, picture_screen_exit_event, UI_EVENT_GESTURE_BOTTON, NULL);
	
	/*!< 显示区域 >!*/
    picture_show_obj = ui_obj_create(picture_screen_obj);
    ui_obj_set_pos(picture_show_obj, 0, 0);
    ui_obj_set_size(picture_show_obj, 320, 240);
	ui_obj_set_draw(picture_show_obj, picture_show_draw_cb);

}

void pictureApp_deinit(void)
{
	ui_obj_del(picture_screen_obj);
}






/*-------------------------------
			event
--------------------------------*/
static void picture_screen_exit_event(struct ui_event_t * e)
{
	ui_screen_back(&screenStack);
}

static void picture_screen_action_event(struct ui_event_t * e)
{
	file_info_t *file_info;
	int type;
	
	/*!< 上一张 >!*/
	if(e->filter == UI_EVENT_GESTURE_LEFT)
	{
		while(1)
		{
			file_info = file_info_get_prev(&FileData.fileInfos);
			type = file_info->type;
			if(type == FFTYPE_JPG || type == FFTYPE_JPEG ||type == FFTYPE_BMP)break;
		}
		ui_disp_draw_show_obj(picture_show_obj);
	}
	/*!< 下一张 >!*/
	else if(e->filter == UI_EVENT_GESTURE_RIGHT)
	{
		while(1)
		{
			file_info = file_info_get_next(&FileData.fileInfos);
			type = file_info->type;
			if(type == FFTYPE_JPG || type == FFTYPE_JPEG ||type == FFTYPE_BMP)break;
		}
		ui_disp_draw_show_obj(picture_show_obj);
	}
	
}







/*-------------------------------
			draw
--------------------------------*/
static void picture_show_draw_cb(ui_obj_t *obj)
{
	static char picture_temp[128];
    ui_area_t area;
	int res;
	
	if(ui_obj_get_show_area(obj, &area) != true){
        return;
    }
	sprintf(picture_temp, "%s/%s", FileData.CurrentDir, FileData.fileInfos.CurFileInfo->name);
	printf("%s\n", picture_temp);
	
	// 背景填充
    area_copy(&ui_draw_dev.area, &area);
	ui_draw_dev.color =  COLOR_MAKE(21, 21, 21);
    ui_draw_fill_rect(&ui_draw_dev, area.x1, area.y1, area.x2, area.y2); 
	// 图片绘画
	switch(FileData.fileInfos.CurFileInfo->type)
	{
	case FFTYPE_BMP:
		res = ui_draw_bmp_area_algin(&ui_draw_dev, picture_temp, &area, 0,0, 0);
		break;
	case FFTYPE_JPG:
	case FFTYPE_JPEG: 
		res = ui_draw_jpeg_area_algin(&ui_draw_dev, picture_temp, &area, 0,0, 0);
		break;
	case FFTYPE_PNG:
		break;
	
	}
	
	ui_draw_dev.color  = COLOR_MAKE(0x9c, 0x1d, 0x75);
	if(res == Return_uERR)
		ui_draw_text_area_align(&ui_draw_dev, "该图片格式不支持浏览！", 24, &area, 0, 0, 0);
		
	// 路径显示
	ui_draw_dev.area.x1 = 0;
	ui_draw_dev.area.y1 = 0;
	ui_draw_text(&ui_draw_dev, 0, 0, FileData.fileInfos.CurFileInfo->name, 24);
	

}











