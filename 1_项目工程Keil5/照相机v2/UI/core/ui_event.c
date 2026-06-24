#include "ui_event.h"
#include "../../../middle/malloc/malloc.h"

/*
 * @brief  对象事件处理函数
 * @param  obj：对象
 * @param  event_code：事件
 * @return 无
 */
void ui_event_send_core(struct ui_obj_t *obj, ui_event_code_t event_code)
{
    int32_t i = 0;
	ui_event_t e;
	
	if(obj->event_cnt == 0) return;
	
	for(i = 0; i < obj->event_cnt; i++) 
	{
		if(obj->event_dsc[i].filter == event_code)
		{
			if(obj->event_dsc[i].cb)
			{
				e.filter = obj->event_dsc[i].filter;
				e.obj = obj;
				e.user_data = obj->event_dsc[i].user_data;
				obj->event_dsc[i].cb(&e);
			}
			break;
		}	
	}
}

/*
 * @brief  对象添加事件
 * @param  obj：对象
 * @param  event_cb：事件回调函数
 * @param  filter：事件
 * @return 无
 */
void ui_obj_add_event(struct ui_obj_t * obj, ui_event_cb_t event_cb, ui_event_code_t filter,void * user_data)
{
    int32_t i = 0;
	
	for(i = 0; i < obj->event_cnt; i++) 
	{
		if(obj->event_dsc[i].filter == filter)
		{
			return;
		}
	}

    obj->event_cnt++;
    obj->event_dsc = myrealloc( obj->event_dsc,obj->event_cnt * sizeof(ui_event_t));

    obj->event_dsc[obj->event_cnt - 1].cb = event_cb;
    obj->event_dsc[obj->event_cnt - 1].filter = filter;
    obj->event_dsc[obj->event_cnt - 1].user_data = user_data;
}


/*
 * @brief  对象移除事件
 * @param  obj：对象
 * @param  event_cb：事件回调函数
 * @return 无
 */
bool ui_obj_remove_event(struct ui_obj_t * obj, ui_event_cb_t event_cb)
{
    int32_t i = 0;
    for(i = 0; i < obj->event_cnt; i++) 
	{
        if(event_cb == NULL || obj->event_dsc[i].cb == event_cb) 
		{
            for(; i < (obj->event_cnt - 1); i++) 
			{
                obj->event_dsc[i] = obj->event_dsc[i + 1];
            }
            obj->event_cnt--;
            obj->event_dsc = myrealloc( obj->event_dsc,obj->event_cnt * sizeof(ui_event_t));
            return true;
        }
    }
    return false;
}









