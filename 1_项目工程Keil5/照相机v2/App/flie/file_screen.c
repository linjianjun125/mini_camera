#include "file_screen.h"
#include <string.h>
#include "../../middle/linklist/linkList.h"
#include "../../middle/malloc/malloc.h"


ui_obj_t *file_srceen_obj;
screen_t file_screen = 
{
	.init = fileApp_init,
	.deinit = fileApp_deinit,
	.screen_obj = &file_srceen_obj,
};

static void file_screen_back_event(struct ui_event_t * e);
static void file_screen_next_dir_event(struct ui_event_t * e);
static void file_screen_prev_dir_event(struct ui_event_t * e);


void fileApp_init(void)
{
	LinkList_Item_t *ListItem;
    file_info_t *file_info;
    int i = 0;
	ui_obj_t *obj;
	

	/*!< 创建界面 >!*/
    file_srceen_obj = ui_disp_creat_screen();
	ui_obj_style_set_bg_color(file_srceen_obj, COLOR_MAKE(21, 21, 21));
	ui_obj_add_event(file_srceen_obj, file_screen_back_event, UI_EVENT_GESTURE_RIGHT, NULL);
	ui_obj_add_event(file_srceen_obj, file_screen_back_event, UI_EVENT_GESTURE_LEFT, NULL);
	
	/*!< 文件目录 >!*/
	ui_obj_t *dir_obj = ui_obj_create(file_srceen_obj);
	ui_obj_set_pos(dir_obj, 0, 0);
	ui_obj_set_size(dir_obj, 320, 40);
	ui_obj_style_set_bg_color(dir_obj, COLOR_MAKE(27, 27, 21));
	ui_obj_style_add_text(dir_obj, FileData.CurrentDir, 24, 0xffff, AREA_ALIGN_LEFT_MID, 10, 0);
	ui_obj_add_event(dir_obj, file_screen_prev_dir_event, UI_EVENT_CLICKED, NULL);

	/*!< 滚动列表 >!*/
	ui_obj_t *scroll_obj = ui_obj_create(file_srceen_obj);
	ui_obj_set_pos(scroll_obj, 0, 40);
	ui_obj_set_size(scroll_obj, 320, 200);
	ui_obj_style_set_bg_color(scroll_obj, COLOR_MAKE(21, 21, 21));
	ui_obj_add_flag(scroll_obj, UI_OBJ_FLAG_SCROLLABLE_VER);
	
	/*!< 文件项 >!*/
    List_HeadFor(&FileData.fileInfos.List, ListItem)
    {
		file_info = (file_info_t*)List_GetOwner(ListItem);
        //file_info_print(file_info);
        obj = ui_obj_create(scroll_obj);
		ui_obj_set_pos(obj, 0, i*40);
		ui_obj_set_size(obj, 320, 40);
		ui_obj_style_set_bg_color(obj, COLOR_MAKE(21, 21, 21));
		ui_obj_style_add_text(obj, file_info->name, 24, COLOR_MAKE(0x9c, 0x1d, 0x75), AREA_ALIGN_BOTTOM_MID, 0, 0);
		ui_obj_add_event(obj, file_screen_next_dir_event, UI_EVENT_CLICKED, file_info);
        i++;
    }
}


void fileApp_deinit(void)
{
	ui_obj_del(file_srceen_obj);
}




/*-------------------------------------------
				event
--------------------------------------------*/
static void file_screen_back_event(struct ui_event_t * e)
{
	ui_screen_back(&screenStack);
}



extern screen_t picture_screen;
static void file_screen_next_dir_event(struct ui_event_t * e)
{
	file_info_t *file_info = e->user_data;
	
	
	if(file_info->type == FFTYPE_DIR)
	{
		strcat(FileData.CurrentDir, "/");
		strcat(FileData.CurrentDir, file_info->name);
		
		file_info_reset(&FileData.fileInfos);
		file_info_dir_scan(&FileData.fileInfos, FileData.CurrentDir);
		printf("ss");
		ui_screen_refresh(&screenStack);
		printf("ee");
	}
	else if(file_info->type == FFTYPE_BMP || file_info->type == FFTYPE_JPG || file_info->type == FFTYPE_JPEG)
	{
		file_info_set_index(&FileData.fileInfos, file_info);
		ui_screen_load(&screenStack, &picture_screen);
	}	
}

static void file_screen_prev_dir_event(struct ui_event_t * e)
{
	if(strcmp(FileData.CurrentDir, "0:") == 0)
	{
		ui_screen_back(&screenStack);
	}
	else
	{
		get_parent_directory(FileData.CurrentDir);
		file_info_reset(&FileData.fileInfos);
		file_info_dir_scan(&FileData.fileInfos, FileData.CurrentDir);
		ui_screen_refresh(&screenStack);
	}
}







