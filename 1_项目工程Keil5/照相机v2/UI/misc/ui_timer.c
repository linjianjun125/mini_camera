#include "ui_timer.h"
#include "../../../system/delay.h"
#include "../../../middle/linklist/linkList.h"
#include "../../middle/malloc/malloc.h"

static LinkList_t TimerList;


/*
 * @brief  获取滴答计时器的值
 * @param  无
 * @return 无
 */
uint32_t lv_tick_get(void)
{

    return SYS_GetTick();
}

/*
 * @brief  计算上次和现在滴答计时器的差值
 * @param  无
 * @return 差值
 */
uint32_t lv_tick_elaps(uint32_t prev_tick)
{
    uint32_t act_time = lv_tick_get();

    /*If there is no overflow in sys_time simple subtract*/
    if (act_time >= prev_tick) 
    {
        prev_tick = act_time - prev_tick;
    }
    else 
    {
        prev_tick = UINT32_MAX - prev_tick + 1;
        prev_tick += act_time;
    }

    return prev_tick;
}

/*
 * @brief  初始化定时器
 * @param  无
 * @return 无
 */
void timer_init(void)
{
    list_init(&TimerList);
}

/*
 * @brief  创建定时器
 * @param  timer_xcb：回调函数
 * @param  period：周期
 * @param  user_data：用户数据
 * @return 无
 */
ui_timer_t *ui_timer_create(lv_timer_cb_t timer_xcb, uint32_t period, void *user_data)
{

    ui_timer_t *new_timer = mymalloc( sizeof(ui_timer_t));

    new_timer->period = period;
    new_timer->timer_cb = timer_xcb;
    new_timer->paused = 0;
    new_timer->last_run = lv_tick_get();
    new_timer->user_data = user_data;
	
	List_InitListItem(&new_timer->ListItem);
	List_SetOwner(&new_timer->ListItem, new_timer);
	list_tail_add(&TimerList, &new_timer->ListItem);
	
    return new_timer;
}

/*
 * @brief  删除定时器
 * @param  del_timer：定时器
 * @return 状态
 */
uint8_t ui_timer_del(ui_timer_t *del_timer)
{
    LinkList_Item_t *ListItem;
    ui_timer_t *timer;
	
    List_HeadFor(&TimerList, ListItem)
    {
        timer = (ui_timer_t*)List_GetOwner(ListItem);
        if(timer == del_timer)
        {
            if(list_remove(ListItem) == false)
            {
                printf("[error] 定时器移除失败\n");
                return 1;
            }
			//printf("[info] 定时器移除成功\n");
			myfree( timer);
            return 0;
        }
    }

    printf("[error] 定时器移除失败\n");
    return 0;
}






void lv_timer_handler(void)
{
    LinkList_Item_t *ListItem;
    ui_timer_t *timer;
    List_HeadFor(&TimerList, ListItem)
    {
        timer = (ui_timer_t*)List_GetOwner(ListItem);
        if(lv_tick_elaps(timer->last_run) >= timer->period)
        {
            timer->timer_cb(timer);
            timer->last_run =  lv_tick_get();
        }
    }
}



