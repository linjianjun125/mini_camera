#ifndef __GUI_EVENT_H
#define __GUI_EVENT_H

#include "ui.h"

struct ui_obj_t;
struct ui_event_t;

enum
{
    UI_EVENT_PRESSED = 1,           // 对象被按下时调用
    UI_EVENT_PRESSING,              // 对象被按下时连续调用
    UI_EVENT_PRESS_LOST,            // 对象仍被按下，但光标/手指已滑离对象时调用
    UI_EVENT_LONG_PRESSED,          // 对象按下超过long_press_time毫秒后调用
    UI_EVENT_LONG_PRESSED_REPEAT,   // 对象被按下超过long_press_time的时间后，每隔long_press_repeat_time毫秒调用
    UI_EVENT_CLICKED,               // 对象被按下，释放时调用(不管按下时间长短)
    UI_EVENT_SHORT_CLICKED,         // 对象被按下，释放时调用(按下时间不超过long_press_time)
    UI_EVENT_GESTURE_TOP,           // 屏幕检测到向上滑动手势
    UI_EVENT_GESTURE_BOTTON,        // 屏幕检测到向下滑动手势
    UI_EVENT_GESTURE_LEFT,          // 屏幕检测到向左滑动手势
    UI_EVENT_GESTURE_RIGHT,         // 屏幕检测到向右滑动手势

    UI_EVENT_SCROLL_BEGIN,
	UI_EVENT_SCROLL_END,
};
typedef uint32_t ui_event_code_t;

typedef void (*ui_event_cb_t)(struct ui_event_t * e);

typedef struct ui_event_dsc_t 
{
    ui_event_cb_t cb;
    void * user_data;
    ui_event_code_t filter;
} ui_event_dsc_t;

typedef struct ui_event_t 
{
	struct ui_obj_t *obj;
    void *user_data;
    ui_event_code_t filter;
} ui_event_t;

void ui_event_send_core(struct ui_obj_t *obj, ui_event_code_t event_code);
struct ui_obj_t* ui_event_get_obj(ui_event_t *event);
void ui_obj_add_event(struct ui_obj_t * obj, ui_event_cb_t event_cb, ui_event_code_t filter,void * user_data);
bool ui_obj_remove_event(struct ui_obj_t * obj, ui_event_cb_t event_cb);





#endif




















