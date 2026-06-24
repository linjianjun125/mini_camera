#ifndef __GUI_INPUT_H
#define __GUI_INPUT_H

#include "ui.h"


#define UI_INDEV_DEF_SCROLL_LIMIT         	20
#define UI_INDEV_DEF_GESTURE_LIMIT        	70
#define UI_INDEV_DEF_GESTURE_MIN_VELOCITY 	3
#define UI_INDEV_DEF_LONG_PRESS_TIME      	400
#define UI_INDEV_DEF_LONG_PRESS_REP_TIME  	100

typedef enum
{
    UI_INDEV_STATE_RELEASED = 0,    // 不按压
    UI_INDEV_STATE_PRESSED          // 按压
} ui_indev_state_t;

typedef struct {
    ui_point_t point;
    ui_indev_state_t state;
    bool continue_reading;
} lv_indev_data_t;

typedef struct ui_indev_drv_t
{
    void (*read_cb)(struct ui_indev_drv_t* indev_drv, lv_indev_data_t* data);  // 数据输入回调函数
    ui_timer_t* read_timer;     // 读取数据的定时器

    uint8_t gesture_min_velocity;
    uint8_t gesture_limit;
    uint16_t long_press_time;
    uint16_t long_press_repeat_time;
    uint8_t scroll_limit;
	
} ui_indev_drv_t;

typedef struct ui_indev_proc_t
{
    ui_indev_state_t state;             // Current state of the input device


    /*Pointer data*/
    struct ui_obj_t* act_obj;          // The object being pressed
    struct ui_obj_t* last_obj;         // The last object which was pressed
    struct ui_obj_t* last_pressed;     // The lastly pressed object
    ui_point_t act_point;               // Current point of input device
    ui_point_t last_point;              // Last point of input device
    ui_point_t vect;                    // Difference between `act_point` and `last_point`
    ui_point_t gesture_sum;             // Count the gesture pixels to check LV_INDEV_DEF_GESTURE_LIMIT
    uint32_t pr_timestamp;              // Pressed time stamp
    uint32_t longpr_rep_timestamp;      // Long press repeat time stamp
	
	uint32_t gesture_event;

    ui_point_t scroll_sum;
    struct ui_obj_t* scroll_obj;

    /*Flags*/
	uint8_t release_sent : 1;
    uint8_t long_pr_sent : 1;
    uint8_t gesture_sent : 1;

} ui_indev_proc_t;

typedef struct ui_indev_t
{
    struct ui_indev_drv_t* driver;     // 驱动器
    ui_indev_proc_t proc;              // 数据
} lv_indev_t;




void ui_indev_init(void (*touchpad_read)(ui_indev_drv_t *, lv_indev_data_t *));
void indev_proc_press(ui_indev_proc_t* proc);
void indev_proc_release(ui_indev_proc_t* proc);
void indev_gesture(ui_indev_proc_t* proc);
void indev_scroll(ui_indev_proc_t * proc);



#endif
