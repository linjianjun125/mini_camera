#include "ui_input.h"
#include "../../../system/delay.h"
#include "../../../middle/malloc/malloc.h"


static lv_indev_t* indev;
static void lv_indev_read_timer_cb(ui_timer_t *e);

void ui_indev_init(void (*touchpad_read)(ui_indev_drv_t *, lv_indev_data_t *))
{
    indev = mymalloc( sizeof(lv_indev_t));
    ui_indev_drv_t *indev_drv = mymalloc( sizeof(ui_indev_drv_t));
    memset(indev, 0x00, sizeof(lv_indev_t));
    memset(indev, 0x00, sizeof(ui_indev_drv_t));

    indev->driver = indev_drv;
    indev->driver->gesture_limit = UI_INDEV_DEF_GESTURE_LIMIT;
    indev->driver->gesture_min_velocity = UI_INDEV_DEF_GESTURE_MIN_VELOCITY;
    indev->driver->long_press_time = UI_INDEV_DEF_LONG_PRESS_TIME;
    indev->driver->long_press_repeat_time = UI_INDEV_DEF_LONG_PRESS_REP_TIME;
    indev->driver->scroll_limit = UI_INDEV_DEF_SCROLL_LIMIT;

    indev->driver->read_cb = touchpad_read;
    indev->driver->read_timer = ui_timer_create(lv_indev_read_timer_cb, 30, indev);
}


static void lv_indev_read_timer_cb(ui_timer_t *e)
{
    lv_indev_data_t data;

    // 读取数据
    if (indev->driver->read_cb) {
        indev->driver->read_cb(indev->driver, &data);
    }
    else {
        printf("indev_read_cb is not registered");
    }

    // 数据处理
    indev->proc.act_point.x = data.point.x;
    indev->proc.act_point.y = data.point.y;
    indev->proc.state = data.state;

    //printf("x:%d y:%d\n", indev->proc.act_point.x, indev->proc.act_point.y);
    if (indev->proc.state == UI_INDEV_STATE_PRESSED)
    {
        indev_proc_press(&indev->proc);
    }
    else
    {
        indev_proc_release(&indev->proc);
    }

    indev->proc.last_point.x = indev->proc.act_point.x;
    indev->proc.last_point.y = indev->proc.act_point.y;
}


/******************************************************************************************
                                   按压状态处理
 *****************************************************************************************/
ui_obj_t* indev_obj_act;
void indev_proc_press(ui_indev_proc_t* proc)
{
    indev_obj_act = ui_obj_search(ui_disp_get_act_screen(), &proc->act_point);
    if(indev_obj_act == NULL)
        printf("err");
    
    // 刚进入PRESSED
    if (proc->act_obj == NULL)
    {
        ui_event_send_core(indev_obj_act, UI_EVENT_PRESSED);
		
        proc->pr_timestamp = lv_tick_get();
		proc->release_sent = 0;
		proc->gesture_sent = 0;
        proc->long_pr_sent = 0;
        proc->vect.x = 0;
        proc->vect.y = 0;
    }
    else
    {
        proc->vect.x = proc->act_point.x - proc->last_point.x;
        proc->vect.y = proc->act_point.y - proc->last_point.y;
    }

    // 处理LV_EVENT_GESTURE
    indev_gesture(proc);

    // 处理LV_EVENT_GESTURE
    indev_scroll(proc);
	

    // 已进入PRESSED，判断是否离开对象
    if (proc->act_obj != NULL && indev_obj_act != proc->act_obj)
    {
        proc->last_point.x = proc->act_point.x;
        proc->last_point.y = proc->act_point.y;
        proc->pr_timestamp = lv_tick_get();
        proc->long_pr_sent = 0;
        proc->vect.x = 0;
        proc->vect.y = 0;

        ui_event_send_core(proc->act_obj, UI_EVENT_PRESS_LOST);
    }

    proc->act_obj = indev_obj_act;


    // 处理LV_EVENT_LONG_PRESSED
    if (proc->long_pr_sent == 0)
    {
        if (lv_tick_elaps(proc->pr_timestamp) > indev->driver->long_press_time)
        {
            ui_event_send_core(indev_obj_act, UI_EVENT_LONG_PRESSED);

            proc->long_pr_sent = 1;
            proc->longpr_rep_timestamp = lv_tick_get();
        }
    }
    // 处理LV_EVENT_LONG_PRESSED_REPEAT
    else
    {
        if (lv_tick_elaps(proc->longpr_rep_timestamp) > indev->driver->long_press_repeat_time)
        {
            ui_event_send_core(indev_obj_act, UI_EVENT_LONG_PRESSED_REPEAT);

            proc->longpr_rep_timestamp = lv_tick_get();
        }
    }
}


/******************************************************************************************
                                    释放状态处理
 *****************************************************************************************/
void indev_proc_release(ui_indev_proc_t* proc)
{
	if(proc->release_sent == 1)
	{
		return;
	}
		
		
    if(proc->act_obj != NULL && proc->scroll_obj == NULL)
    {
        // 处理LV_EVENT_SHORT_CLICKED
        if (proc->long_pr_sent == 0)
        {
            ui_event_send_core(indev->proc.act_obj, UI_EVENT_SHORT_CLICKED);
        }

        // 处理LV_EVENT_CLICKED
        ui_event_send_core(indev->proc.act_obj, UI_EVENT_CLICKED);

		proc->long_pr_sent = 0;
        proc->pr_timestamp = 0;
        proc->longpr_rep_timestamp = 0;
        proc->act_obj = NULL;
    }

    if(proc->scroll_obj != NULL)
    {
		ui_event_send_core(indev->proc.act_obj, UI_EVENT_SCROLL_END);
        proc->scroll_obj = NULL;
		proc->act_obj = NULL;
        proc->scroll_sum.x = 0;
        proc->scroll_sum.y = 0;
    }
	
	if(proc->gesture_sent == 1)
	{
		ui_obj_t *act_screen_obj = ui_disp_get_act_screen(); 
		ui_event_send_core(act_screen_obj, proc->gesture_event);
		proc->gesture_sent = 0;
	}
	
	proc->release_sent = 1;

}


/******************************************************************************************
                                    姿态检测处理
 *****************************************************************************************/
void indev_gesture(ui_indev_proc_t* proc)
{
    if (proc->gesture_sent == 1)
        return;
		
	ui_obj_t *act_screen_obj = ui_disp_get_act_screen(); 

    if ((LV_ABS(proc->vect.x) < indev->driver->gesture_min_velocity) &&
        (LV_ABS(proc->vect.y) < indev->driver->gesture_min_velocity))
    {
        proc->gesture_sum.x = 0;
        proc->gesture_sum.y = 0;
    }

    /*Count the movement by gesture*/
    proc->gesture_sum.x += proc->vect.x;
    proc->gesture_sum.y += proc->vect.y;

    if ((LV_ABS(proc->gesture_sum.x) > indev->driver->gesture_limit))
    {
		if (proc->gesture_sum.x > 0)
		{
			proc->gesture_event = UI_EVENT_GESTURE_RIGHT;
			//ui_event_send_core(act_screen_obj, UI_EVENT_GESTURE_RIGHT);
		}
		else
		{
			proc->gesture_event = UI_EVENT_GESTURE_LEFT;
			//ui_event_send_core(act_screen_obj, UI_EVENT_GESTURE_LEFT);
		}
		proc->gesture_sent = 1;
	}
	else if((LV_ABS(proc->gesture_sum.y) > indev->driver->gesture_limit))
	{
		if (proc->gesture_sum.y > 0)
		{
			proc->gesture_event = UI_EVENT_GESTURE_BOTTON;
			//ui_event_send_core(act_screen_obj, UI_EVENT_GESTURE_BOTTON);
		}
		else
		{
			proc->gesture_event = UI_EVENT_GESTURE_TOP;
			//ui_event_send_core(act_screen_obj, UI_EVENT_GESTURE_TOP);
		}
		proc->gesture_sent = 1;
	}
}




ui_obj_t * find_scroll_obj(ui_indev_proc_t * proc);
/******************************************************************************************
                                    滚动检测处理
 *****************************************************************************************/
void indev_scroll(ui_indev_proc_t * proc)
{

    ui_obj_t * scroll_obj = proc->scroll_obj;

    proc->scroll_sum.x += proc->vect.x;
    proc->scroll_sum.y += proc->vect.y;

    /*If there is no scroll object yet try to find one*/
    if(scroll_obj == NULL) 
    {
        if(LV_ABS(proc->scroll_sum.x) > indev->driver->scroll_limit || LV_ABS(proc->scroll_sum.y) > indev->driver->scroll_limit)
        {
            scroll_obj = find_scroll_obj(proc);
            
            if(scroll_obj == NULL)
                return;

            ui_event_send_core(scroll_obj, UI_EVENT_SCROLL_BEGIN);
            proc->scroll_obj = scroll_obj;
        }
    }

    /*Set new position or scroll if the vector is not zero*/
    if(scroll_obj != NULL && (proc->vect.x != 0 || proc->vect.y != 0) )
    {
        if( (LV_ABS(proc->vect.x) > LV_ABS(proc->vect.y)) && 
            (ui_obj_is_has_flag(scroll_obj, UI_OBJ_FLAG_SCROLLABLE_HOR) == true))
        {
            ui_obj_sroll(scroll_obj, proc->vect.x, 0);
            ui_disp_draw_show_obj(scroll_obj);
        }
        else if((LV_ABS(proc->vect.x) < LV_ABS(proc->vect.y)) && 
            (ui_obj_is_has_flag(scroll_obj, UI_OBJ_FLAG_SCROLLABLE_VER) == true))
        {
            ui_obj_sroll(scroll_obj, 0, proc->vect.y);
            ui_disp_draw_show_obj(scroll_obj);
        }
    }
}


ui_obj_t * find_scroll_obj(ui_indev_proc_t * proc)
{
    ui_obj_t * obj_act = proc->act_obj;

    while(obj_act) 
    {
        if( ui_obj_is_has_flag(obj_act, UI_OBJ_FLAG_SCROLLABLE_HOR) == false &&
            ui_obj_is_has_flag(obj_act, UI_OBJ_FLAG_SCROLLABLE_VER) == false)
        {
            obj_act = ui_obj_get_parent(obj_act);
        }
        else
        {
            return obj_act;
        }
    }

    return NULL;
}







