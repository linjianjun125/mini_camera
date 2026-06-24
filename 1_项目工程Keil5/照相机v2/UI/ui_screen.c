#include "ui_screen.h"
#include "ui.h"
#include "../../middle/malloc/malloc.h"


/*
 * @brief  初始化页面栈
 * @param  screenStack：页面栈
 * @param  size：页面栈大小
 * @return 无
 */
void ui_screen_init(screenStack_t *screenStack, int size)
{
	screenStack->screen = mymalloc(size * sizeof(ui_obj_t*));
	memset(screenStack->screen, 0x00, size * sizeof(ui_obj_t*));
    screenStack->top = -1;
}

/*
 * @brief  获取现在的页面
 * @param  screenStack：页面栈
 * @return 当前页面
 */
screen_t* ui_screen_get_current_screen(screenStack_t *screenStack)
{
	if(screenStack->top == -1)
		return NULL;
		
    return screenStack->screen[screenStack->top];
}

/*
 * @brief  刷新当前的页面
 * @param  screenStack：页面栈
 * @return 无
 */
uint8_t ui_screen_refresh(screenStack_t *screenStack)
{
	screen_t* screen;
	
	if(screenStack->top >= 0){
		screen = screenStack->screen[screenStack->top];
		if(screen->deinit != NULL)	screen->deinit();
		if(screen->init != NULL)	screen->init();
	}
	
	// 刷新显示
	ui_disp_set_act_screen(*screen->screen_obj);
    ui_disp_draw_show_act_screen();

    return 0;
}

/*
 * @brief  加载页面到页面栈中
 * @param  screenStack：页面栈
 * @param  new_screen：新的页面
 * @return 状态
 */
uint8_t ui_screen_load(screenStack_t *screenStack, screen_t* new_screen)
{
	screen_t *old_screen;
	 
	if(new_screen == NULL || new_screen == NULL)
	{
		printf("[info] screen_load 该页面为空\n");
		return 0;
	}
	// 删除旧界面
	if(screenStack->top >= 0){
		old_screen = screenStack->screen[screenStack->top];
		if(old_screen->deinit != NULL)	old_screen->deinit();
	}
	
	// 创建新界面
    screenStack->top ++;
    screenStack->screen[screenStack->top] = new_screen;
    if(new_screen->init != NULL) new_screen->init();

	// 刷新显示
	ui_disp_set_act_screen(*new_screen->screen_obj);
    ui_disp_draw_show_act_screen();

    return 0;
}

/*
 * @brief  返回页面栈的上个页面
 * @param  screenStack：页面栈
 * @return 状态
 */
uint8_t ui_screen_back(screenStack_t *screenStack)
{
	 screen_t *old_screen, *new_screen;
	 
	// 删除旧界面
    old_screen = screenStack->screen[screenStack->top];
	if(old_screen->deinit != NULL)	old_screen->deinit();

	// 创建新界面
    screenStack->top --;
	new_screen = screenStack->screen[screenStack->top];
    if(new_screen->init != NULL) new_screen->init();
	
	// 刷新显示
    ui_disp_set_act_screen(*new_screen->screen_obj);
    ui_disp_draw_show_act_screen();

    return 0;
}






















