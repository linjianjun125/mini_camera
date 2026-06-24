#ifndef __GUI_DISP_H
#define __GUI_DISP_H

#include "ui.h"


typedef struct ui_disp_t 
{
    ui_coord_t hor_res; 
    ui_coord_t ver_res;
    struct ui_obj_t* act_scr;
	
} ui_disp_t;


ui_disp_t* ui_disp_init(int w, int h);
int ui_disp_get_width(void);
int ui_disp_get_height(void);
struct ui_obj_t* ui_disp_creat_screen(void);
void ui_disp_set_act_screen(struct ui_obj_t* disp_obj);
struct ui_obj_t* ui_disp_get_act_screen(void);
void ui_disp_draw_show_act_screen(void);
void ui_disp_draw_show_obj(struct ui_obj_t* obj);

void obj_refr_timer_cb(ui_timer_t *e);

#endif

