#include "ui_task.h"
#include "ui.h"
#include "../../devices/lcdmcu/lcdmcu.h"
#include "../../devices/touch/touch.h"

static void touchpad_read(ui_indev_drv_t * indev_drv, lv_indev_data_t * data);
static int ui_disp_width = 320;
static int ui_disp_height = 240;
extern screen_t app_screen;
extern screen_t file_screen;
extern screen_t calculator_screen;
extern screen_t game2048_screen;



TaskHandle_t  ui_task_Handler;    
void ui_task(void *pvParameters)
{
	/*!< 初始化timer >!*/
    timer_init();
	
	/*!< 初始化indev >!*/
	ui_indev_init(touchpad_read);
	
	/*!< 初始化disp >!*/
	lcd_display_dir(LCDMCU_DIR_HOR);
	ui_draw_dev_t ui_draw_dev = 
	{
		.color = 0x2478,
		.ui_draw_point = lcdmcu_draw_point,
		.fill_color = lcdmcu_fill_color,
		.fill_colors = lcdmcu_fill_colors,
		.refresh_disp = lcdmcu_refinsh_show,
		.area = {0, 0, ui_disp_width -1, ui_disp_height-1}
	};
	ui_draw_dev_init(&ui_draw_dev);
	ui_disp_init(ui_disp_width, ui_disp_height);
	
	
	/*!< 初始化页面 >!*/
	ui_screen_init(&screenStack, 10);
    ui_screen_load(&screenStack, &app_screen);

	
    while(1)
    {                     
        lv_timer_handler();
        vTaskDelay(5);
    }
}




/******************************************************************************************
                                      输入设备
******************************************************************************************/
static void touchpad_read(ui_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
	uint16_t x, y;
    static uint16_t last_x = 0;
    static uint16_t last_y = 0;
	bool status = lcd_touch_scan(&x, &y);
	
	last_x = 320 - y;
	last_y = x;

	
    if(status) {
        data->state = UI_INDEV_STATE_PRESSED;
		//printf("%d, %d\n", last_x, last_y);
    } else {
        data->state = UI_INDEV_STATE_RELEASED;
    }
	
	
    data->point.x = last_x;
    data->point.y = last_y;
}
