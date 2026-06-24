#ifndef __UI_SCREEN_H
#define __UI_SCREEN_H



#include "sys.h"
#include "core/ui_obj.h"


typedef struct
{
    struct ui_obj_t** screen_obj;
    void (*init)(void);
    void (*deinit)(void);
}screen_t;


// 页面堆栈结构体
typedef struct {
    screen_t** screen;
    int8_t top;
} screenStack_t;

void ui_screen_init(screenStack_t *screenStack, int size);
screen_t* ui_screen_get_current_screen(screenStack_t *screenStack);
uint8_t ui_screen_refresh(screenStack_t *screenStack);
uint8_t ui_screen_load(screenStack_t *screenStack, screen_t* new_screen);
uint8_t ui_screen_back(screenStack_t *screenStack);



#endif

