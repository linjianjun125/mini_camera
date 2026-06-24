#ifndef __GUI_TIMER_H
#define __GUI_TIMER_H

#include <stdint.h>
#include "../../../middle/linklist/linkList.h"

struct ui_timer_t;

typedef void (*lv_timer_cb_t)(struct ui_timer_t *);

typedef struct ui_timer_t
{
    uint32_t period;        	// 执行回调函数周期
    uint32_t last_run;      	// 时间记数
    lv_timer_cb_t timer_cb; 	// 函调函数
	LinkList_Item_t ListItem;	// 链表节点
    void *user_data;        	// 用户数据
    uint32_t paused : 1;    	// 标志-定时器暂停
} ui_timer_t;

uint32_t lv_tick_get(void);
uint32_t lv_tick_elaps(uint32_t prev_tick);

void lv_timer_handler(void);
void timer_init(void);
ui_timer_t *ui_timer_create(lv_timer_cb_t timer_xcb, uint32_t period, void *user_data);
uint8_t ui_timer_del(ui_timer_t *timer);

#endif

