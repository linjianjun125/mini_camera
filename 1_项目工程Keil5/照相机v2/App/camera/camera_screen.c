#include "camera_screen.h"
#include "../../system/debug.h"
#include "../../system/delay.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/fatfs/ff.h"
#include "../../devices/camera/camera.h"
#include "../../devices/camera/camera_ov5640.h"
#include "../../devices/lcdmcu/lcdmcu.h"

ui_obj_t *camera_screen_obj;
screen_t camera_screen = 
{
	.init = cameraApp_init,
	.deinit = cameraApp_deinit,
	.screen_obj = &camera_screen_obj,
};

static void camera_app_exit_event(struct ui_event_t * e);
static void camera_app_photo_event(struct ui_event_t * e);

void cameraApp_init(void)
{
	camera_screen_obj = ui_disp_creat_screen();
	ui_obj_add_event(camera_screen_obj, camera_app_exit_event, UI_EVENT_GESTURE_RIGHT, NULL);
	ui_obj_add_event(camera_screen_obj, camera_app_exit_event, UI_EVENT_GESTURE_LEFT, NULL);
	ui_obj_add_event(camera_screen_obj, camera_app_photo_event, UI_EVENT_GESTURE_TOP, NULL);
	ui_obj_add_event(camera_screen_obj, camera_app_photo_event, UI_EVENT_GESTURE_BOTTON, NULL);
	
	lcd_display_dir(LCDMCU_DIR_VER);
	ov5640_open();
	camera_show_init();
	camera_show_start();
}

void cameraApp_deinit(void)
{
	printf("sss");
	ui_obj_del(camera_screen_obj);
	
	ov5640_close();
	lcd_display_dir(LCDMCU_DIR_HOR);
}



/*-------------------------------
			event
--------------------------------*/
static void camera_app_exit_event(struct ui_event_t * e)
{
	camera_show_exit();
	ui_screen_back(&screenStack);
}


static char camera_phone_name[256];
static void camera_app_photo_event(struct ui_event_t * e)
{
	camera_new_pathname(camera_phone_name, 0);
	camera_photo_bmp(camera_phone_name);
}









