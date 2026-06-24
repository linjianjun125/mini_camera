#include "main_screen.h"
#include "main_screen_icon.h"
#include "../../system/debug.h"
#include "../../system/delay.h"
#include "../../middle/malloc/malloc.h"
#include "usbd_core.h"

ui_obj_t *app_srceen_obj;
screen_t app_screen = 
{
	.init = main_screen_init,
	.deinit = main_screen_deinit,
	.screen_obj = &app_srceen_obj,
};



extern USBD_HandleTypeDef USBD_Device;
/******************************************************************************************
 *                                          App界面
 *****************************************************************************************/
static char* app_name_list[] = 
{"照相",  "文件", "传输",
 "计算器","2048",
};
static uint16_t app_icon_color_list[] = 
{COLOR_MAKE(66, 88, 17), COLOR_MAKE(33, 21, 67), COLOR_MAKE(21, 77, 90),
 COLOR_MAKE(0x71, 0xa1, 0x90), COLOR_MAKE(0x21, 0x77, 0x90)
};
static int home_scroll_dis_x = 0, home_scroll_dis_y = 0;
static ui_obj_t *top_obj, *home_scroll_obj, *app_obj[10];
static ui_timer_t *home_timer;
static void app_clicked_event_cb(struct ui_event_t * e);
static void home_screen_refr_timer_cb(ui_timer_t *timer);
static ui_style_text_t *time_style_text;


void main_screen_init(void)
{
	int i = 0, j = 0;
	app_srceen_obj = ui_disp_creat_screen();
	ui_obj_style_set_bg_color(app_srceen_obj, COLOR_MAKE(21, 21, 21));
	
	/*!< 时间显示 >!*/
	top_obj = ui_obj_create(app_srceen_obj);
	ui_obj_set_pos(top_obj, 0, 0);
	ui_obj_set_size(top_obj, 320, 24);
	ui_obj_style_set_bg_color(top_obj, COLOR_MAKE(21, 21, 21));
	time_style_text = 
	ui_obj_style_add_text(top_obj, TimeData.time_str, 24, 0xffff, AREA_ALIGN_LEFT_MID, 10, 0);			// 时间
	ui_obj_style_add_icon(top_obj, app_screen_icon1, 24, 24, 0xffff, AREA_ALIGN_RIGHT_MID, -100, 0);	// 电量图标
	ui_obj_style_add_text(top_obj, "80%", 24, 0xffff, AREA_ALIGN_RIGHT_MID, -10, 0);					// 电量多少
	
	/*!< 滑动界面>!*/
	home_scroll_obj = ui_obj_create(app_srceen_obj);
	ui_obj_set_pos(home_scroll_obj, 0, 24);
	ui_obj_set_size(home_scroll_obj, 320, 200);
	ui_obj_add_flag(home_scroll_obj, UI_OBJ_FLAG_SCROLLABLE_HOR);
	ui_obj_add_flag(home_scroll_obj, UI_OBJ_FLAG_SCROLLABLE_VER);
	ui_obj_style_set_bg_color(home_scroll_obj, COLOR_MAKE(21, 21, 21));
	ui_obj_set_draw(home_scroll_obj, ui_obj_style_draw_cb);
	/*!< APP>!*/
	for(int k = 0; k < 5; k++)
	{
		app_obj[k] = ui_obj_create(home_scroll_obj);
		ui_obj_set_pos(app_obj[k], 5 + 155 * i, 10 + 200*j);
		ui_obj_set_size(app_obj[k], 155-5, 200-5);
		ui_obj_style_set_bg_color(app_obj[k], COLOR_MAKE(10, 21, 21));
		ui_obj_style_add_icon(app_obj[k], app_screen_icon[k], 80, 80, app_icon_color_list[k], AREA_ALIGN_TOP_MID, 0, 30);
		ui_obj_style_add_text(app_obj[k], app_name_list[k], 32, 0x4566, AREA_ALIGN_BOTTOM_MID, 0, -30);
		ui_obj_add_event(app_obj[k], app_clicked_event_cb, UI_EVENT_CLICKED, NULL);
		i++;
		if ((k + 1) % 3 == 0)
		{
			j++;
			i = 0;
		}
	}
	
	ui_obj_sroll(home_scroll_obj, home_scroll_dis_x, home_scroll_dis_y);
	home_timer = ui_timer_create(home_screen_refr_timer_cb, 100, NULL);

}


void main_screen_deinit(void)
{
	ui_timer_del(home_timer);
	home_scroll_dis_x = ui_obj_sroll_x(home_scroll_obj);
	home_scroll_dis_y = ui_obj_sroll_y(home_scroll_obj);
	ui_obj_del(app_srceen_obj);
}




/*-------------------------------
			event
--------------------------------*/
extern screen_t camera_screen;
extern screen_t file_screen;
extern screen_t transfer_screen;
extern screen_t calculator_screen;
extern screen_t game2048_screen;

static void app_clicked_event_cb(struct ui_event_t * e)
{
	ui_obj_t *click_app_obj = e->obj;
	
	/*!< camera_screen >!*/
	if(click_app_obj == app_obj[0]){
		ui_screen_load(&screenStack, &camera_screen);
	}
	
	/*!< file_screen >!*/
	else if(click_app_obj == app_obj[1]){
		ui_screen_load(&screenStack, &file_screen);
	}
	
	/*!< transfer_screen >!*/
	else if(click_app_obj == app_obj[2]){
		ui_screen_load(&screenStack, &transfer_screen);
	}
	
	/*!< calculator_screen >!*/
	else if(click_app_obj == app_obj[3]){
		ui_screen_load(&screenStack, &calculator_screen);
	}
	
	/*!< game2048_screen >!*/
	else if(click_app_obj == app_obj[4]){
		ui_screen_load(&screenStack, &game2048_screen);
	}
}


static void home_screen_refr_timer_cb(ui_timer_t *timer)
{
	ui_style_text_set_text(time_style_text, TimeData.time_str);
	ui_disp_draw_show_obj(top_obj);
}










