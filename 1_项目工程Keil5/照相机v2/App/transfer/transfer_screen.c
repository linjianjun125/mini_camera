#include "transfer_screen.h"
#include "../../system/debug.h"
#include "../../system/delay.h"
#include "../../middle/malloc/malloc.h"


ui_obj_t *transfer_screen_obj;
screen_t transfer_screen = 
{
	.init = transferApp_init,
	.deinit = transferApp_deinit,
	.screen_obj = &transfer_screen_obj,
};
static ui_obj_t *transfer_show_obj;
static ui_style_text_t* transfer_status_text;
static ui_timer_t *transfer_timer;
static void transfer_screen_exit_event(struct ui_event_t * e);
static void transfer_screen_refr_timer_cb(ui_timer_t *timer);




void transferApp_init(void)
{
	/*!< 创建界面 >!*/
	transfer_screen_obj = ui_disp_creat_screen();
	ui_obj_style_set_bg_color(transfer_screen_obj,COLOR_MAKE(21, 21, 21));
	ui_obj_add_event(transfer_screen_obj, transfer_screen_exit_event, UI_EVENT_GESTURE_LEFT, NULL);
	ui_obj_add_event(transfer_screen_obj, transfer_screen_exit_event, UI_EVENT_GESTURE_RIGHT, NULL);
	
	/*!< 显示区域 >!*/
    transfer_show_obj = ui_obj_create(transfer_screen_obj);
    ui_obj_set_pos(transfer_show_obj, 0, 0);
    ui_obj_set_size(transfer_show_obj, 320, 240);
	transfer_status_text = ui_obj_style_add_text(transfer_show_obj, "未连接", 32, 0x8765, AREA_ALIGN_CENTER, 0, 0);
	
	transfer_timer = ui_timer_create(transfer_screen_refr_timer_cb, 100, NULL);
	transfer_start();
}

void transferApp_deinit(void)
{
	ui_obj_del(transfer_screen_obj);
	ui_timer_del(transfer_timer);
	transfer_close();
}




/*-------------------------------
			event
--------------------------------*/
static void transfer_screen_exit_event(struct ui_event_t * e)
{
	ui_screen_back(&screenStack);
}

static void transfer_screen_refr_timer_cb(ui_timer_t *timer)
{
	if(transfer_status() == 1)
	{
		ui_style_text_set_text(transfer_status_text, "已连接");
	}
	else
	{
		ui_style_text_set_text(transfer_status_text, "未连接");
	}
	ui_disp_draw_show_obj(transfer_show_obj);
}





