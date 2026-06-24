#include "game2048_screen.h"
#include "game2048.h"
#include <string.h>


ui_obj_t *game2048_srceen_obj;
screen_t game2048_screen =
{
	.init = game2048App_init,
	.deinit = game2048App_deinit,
	.screen_obj = &game2048_srceen_obj
};


/*!<< ui界面 >>!*/
ui_obj_t *game2048_map_obj;
ui_obj_t *game2048_button_obj[2];	//返回 重新开始
static void game2048_select_clicked_event_cb(struct ui_event_t *e);
static void game2048_clicked_event_cb(struct ui_event_t *e);
static void game2048_map_obj_style_draw_cb(ui_obj_t* obj);
static void game2048_updata_map(void);

/*!<< 2048 >>!*/
int board[SIZE][SIZE];


void game2048App_init(void)
{
	initBoard(board);

	/*!< 界面 >!*/
	game2048_srceen_obj = ui_disp_creat_screen();
	ui_obj_style_set_bg_color(game2048_srceen_obj, COLOR_MAKE(0x21, 0x21, 0x21));
	ui_obj_add_event(game2048_srceen_obj, game2048_clicked_event_cb, UI_EVENT_GESTURE_TOP, NULL);
	ui_obj_add_event(game2048_srceen_obj, game2048_clicked_event_cb, UI_EVENT_GESTURE_BOTTON, NULL);
	ui_obj_add_event(game2048_srceen_obj, game2048_clicked_event_cb, UI_EVENT_GESTURE_LEFT, NULL);
	ui_obj_add_event(game2048_srceen_obj, game2048_clicked_event_cb, UI_EVENT_GESTURE_RIGHT, NULL);
		
	/*!< 按键1 >!*/
	game2048_button_obj[0] = ui_obj_create(game2048_srceen_obj);
	ui_obj_set_pos(game2048_button_obj[0], 5, 5);
	ui_obj_set_size(game2048_button_obj[0], 60, 30);
	ui_obj_add_event(game2048_button_obj[0], game2048_select_clicked_event_cb, UI_EVENT_CLICKED, NULL);
	ui_obj_style_add_text(game2048_button_obj[0], "返回", 32, 0xffff, 0, 0, 0);
	/*!< 按键2 >!*/
	game2048_button_obj[1] = ui_obj_create(game2048_srceen_obj);
	ui_obj_set_pos(game2048_button_obj[1], 5, 40);
	ui_obj_set_size(game2048_button_obj[1], 60, 30);
	ui_obj_add_event(game2048_button_obj[1], game2048_select_clicked_event_cb, UI_EVENT_CLICKED, NULL);
	ui_obj_style_add_text(game2048_button_obj[1], "重新", 32, 0xffff, 0, 0, 0);

	/*!< 地图 >!*/
	game2048_map_obj = ui_obj_create(game2048_srceen_obj);
	ui_obj_set_pos(game2048_map_obj, 80, 5);
	ui_obj_set_size(game2048_map_obj, 240, 230);
	ui_obj_style_set_bg_color(game2048_map_obj, 0xffff);
	ui_obj_set_draw(game2048_map_obj, game2048_map_obj_style_draw_cb);
}


void game2048App_deinit(void)
{
	ui_obj_del(game2048_srceen_obj);
}




/*-------------------------------------------
				事件
--------------------------------------------*/
static void game2048_select_clicked_event_cb(struct ui_event_t *e)
{
	if(e->obj == game2048_button_obj[0])
	{
		ui_screen_back(&screenStack);
	}
	else if(e->obj == game2048_button_obj[1])
	{
		initBoard(board);
		game2048_updata_map();
	}
}

static void game2048_clicked_event_cb(struct ui_event_t *e)
{
	if (e->filter == UI_EVENT_GESTURE_TOP)
	{
		if (moveUp(board)){
			generateNewNumber(board);
		}
	}
	else if (e->filter == UI_EVENT_GESTURE_BOTTON)
	{
		if (moveDown(board)){
			generateNewNumber(board);
		}
	}
	else if (e->filter == UI_EVENT_GESTURE_LEFT)
	{
		if (moveLeft(board)){
			generateNewNumber(board);
		}
	}
	else if (e->filter == UI_EVENT_GESTURE_RIGHT)
	{
		if (moveRight(board)){
			generateNewNumber(board);
		}
	}
	game2048_updata_map();
	if (!canMove(board)) {
		printf("游戏结束！\n");
     }
}


/*-------------------------------------------
			obj_draw_callback		
--------------------------------------------*/
static char* game2048_text[16] = {"2", "4", "8", "16", "32", "64", "128","256", "512", "1024", "2048", "4096"};
static int game2048_nub[16] = {2, 4, 8, 16, 32, 64, 128, 265, 512, 1024,2048, 4096};
static void game2048_map_obj_style_draw_cb(ui_obj_t* obj)
{
	ui_area_t draw_area, obj_area, area;
	int posx, posy;
	
	// 获取对象区域和显示区域
	if(ui_obj_get_show_area(obj, &draw_area) != true){
        return;
    }
	area_copy(&ui_draw_dev.area, &draw_area);
	ui_obj_get_area(obj, &obj_area);
	
	// 绘画地图
    for (int i = 0; i < SIZE; i++) 
    {
        for (int j = 0; j < SIZE; j++) 
        {
			posx = obj_area.x1 + j*58;
			posy = obj_area.y1 + i*58;	
			ui_draw_dev.color = 0x2312;
			ui_draw_fill_rect(&ui_draw_dev, posx, posy, posx + 53, posy + 53);

            if (board[i][j] != 0)
			{
				for(int k = 0; k < 12; k++)
				{
					if(game2048_nub[k] == board[i][j])
					{
						area.x1 = posx, area.y1 = posy;
						area.x2 = posx + 53,area.y2 = posy + 53;
						ui_draw_dev.color = 0x8122;
						ui_draw_text_area_align(&ui_draw_dev, game2048_text[k], 32, &area, 0, 0, 0);
					}
				}
			}
        }
    }
}


static void game2048_updata_map(void)
{
	ui_disp_draw_show_obj(game2048_map_obj);
}










