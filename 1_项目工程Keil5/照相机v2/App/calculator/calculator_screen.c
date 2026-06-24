#include "calculator_screen.h"
#include "calculator.h"
#include <string.h>



ui_obj_t *calculator_srceen_obj;
screen_t calculator_screen =
{
	.init = calculatorApp_init,
	.deinit = calculatorApp_deinit,
	.screen_obj = &calculator_srceen_obj
};

/*!<< ui界面 >>!*/
static ui_obj_t *calculator_show;
static ui_style_text_t *calculator_text_style;
static ui_obj_t *calculator_btn[6 * 3];
char *calculator_btn_text[6 * 3] = 
{
	"7", "8", "9", "+", "*","del", 
	"4", "5", "6", "/", "-","C", 
	"3", "2", "1", "0",".", "=",
};
	
char calculator_show_text[256] = {'\0'};
static void calculator_btn_clicked_event(struct ui_event_t *e);
static void calculator_screen_exit_event(struct ui_event_t *e);
int flag = 0;


void calculatorApp_init(void)
{
	int i = 0, j = 0;
	memset(calculator_show_text, '\0', 256);
	
	calculator_srceen_obj = ui_disp_creat_screen();
	ui_obj_style_set_bg_color(calculator_srceen_obj, COLOR_MAKE(21, 21, 21));
	ui_obj_add_event(calculator_srceen_obj, calculator_screen_exit_event, UI_EVENT_GESTURE_LEFT, NULL);
	ui_obj_add_event(calculator_srceen_obj, calculator_screen_exit_event, UI_EVENT_GESTURE_RIGHT, NULL);
	
	/*!< 显示结果部 >!*/
	calculator_show = ui_obj_create(calculator_srceen_obj);
	ui_obj_set_pos(calculator_show, 5, 5);
	ui_obj_set_size(calculator_show, 308, 70);
	ui_obj_style_set_bg_color(calculator_show, COLOR_MAKE(27, 27, 21));
	calculator_text_style = 
	ui_obj_style_add_text(calculator_show, calculator_show_text, Font_Size24, 0xffff, AREA_ALIGN_RIGHT_MID,-5,0);
	
	/*!< 键盘输入部分 >!*/
	int size = 52;
	for (int k = 0; k < 18; k++)
	{
		calculator_btn[k] = ui_obj_create(calculator_srceen_obj);
		ui_obj_set_pos(calculator_btn[k], 5 + i * size, 80 + j * size);
		ui_obj_set_size(calculator_btn[k], size-5, size-5);
		ui_obj_add_event(calculator_btn[k], calculator_btn_clicked_event, UI_EVENT_CLICKED, calculator_btn_text[k]);
		ui_obj_style_set_bg_color(calculator_btn[k], COLOR_MAKE(27, 27, 21));
		ui_obj_style_add_text(calculator_btn[k], calculator_btn_text[k], Font_Size24, 0xffff, 0, 0, 0);
		i++;
		if ((k + 1) % 6 == 0)
		{
			j++;
			i = 0;
		}
	}

}

void calculatorApp_deinit(void)
{
	ui_obj_del(calculator_srceen_obj);
}



/*-------------------------------------------
				事件
--------------------------------------------*/
static void calculator_btn_clicked_event(struct ui_event_t *e)
{
	const char *text = e->user_data;
	char result[32];
		
	if (strcmp(text, "=") == 0)
	{
		if(evaluate(calculator_show_text, result)==0){
			strcat(calculator_show_text, "=");
			strcat(calculator_show_text, result);
		}
		else{
			sprintf(calculator_show_text,"ERROR");
		}
	}
	else if (strcmp(text, "C") == 0)
	{
		memset(calculator_show_text, '\0', 256);
	}
	else if (strcmp(text, "del") == 0)
	{
		calculator_show_text[strlen(calculator_show_text) - 1] = '\0';
	}
	else // 追加
	{
		strcat(calculator_show_text, text);
	}

	ui_style_text_set_text(calculator_text_style, calculator_show_text);
	ui_disp_draw_show_obj(calculator_show);
	
}



static void calculator_screen_exit_event(struct ui_event_t *e)
{
	ui_screen_back(&screenStack);
}





