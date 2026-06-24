#ifndef __GUI_OBJ_H
#define __GUI_OBJ_H

#include "ui_style.h"
#include "ui.h"


struct ui_obj_t ;
typedef void (*lv_obj_draw_cb)(struct ui_obj_t *obj);

enum 
{
    UI_OBJ_FLAG_HIDDEN          = (0x00000001),  // 隐藏标志
    UI_OBJ_FLAG_CHECKABLE       = (0x00000002),  // 点击使能
    UI_OBJ_FLAG_SCROLLABLE_HOR  = (0x00000004),  // 滚动使能_左右
    UI_OBJ_FLAG_SCROLLABLE_VER  = (0x00000008),  // 滚动使能_上下
    UI_OBJ_FLAG_SCROLLABLE_ALL  = (UI_OBJ_FLAG_SCROLLABLE_VER|UI_OBJ_FLAG_SCROLLABLE_HOR),  // 滚动使能
};
typedef uint32_t lv_obj_flag_t;


typedef struct ui_obj_t 
{
	// 对象树
	struct ui_obj_t* screen;
    struct ui_obj_t* parent;
    struct ui_obj_t** children;
    uint32_t child_cnt; 
	
	// 对象位置
	ui_coord_t width;
	ui_coord_t height;
	ui_coord_t offx;
	ui_coord_t offy;
	
	// 滚动属性
	ui_coord_t scoll_limit_x;
	ui_coord_t scoll_limit_y;
	ui_coord_t scool_x;
	ui_coord_t scool_y;
	
	// 对象属性
    struct ui_style_t *style;
    lv_obj_draw_cb draw_cb;
	
	lv_obj_flag_t flags;
	uint8_t event_cnt; 
	struct ui_event_dsc_t *event_dsc;
	
	ui_timer_t* refr_timer; 
	void* use_data;
} ui_obj_t;



struct ui_obj_t* ui_obj_create(struct ui_obj_t* parent);
void ui_obj_del(struct ui_obj_t* parent);
uint32_t lv_obj_get_index(const ui_obj_t * obj);
struct ui_obj_t* ui_obj_get_parent(const ui_obj_t* obj);

void ui_obj_add_flag(struct ui_obj_t* obj, lv_obj_flag_t flag);
void ui_obj_clear_flag(struct ui_obj_t* obj, lv_obj_flag_t flag);
bool ui_obj_is_has_flag(const struct ui_obj_t *obj, lv_obj_flag_t f);
bool ui_obj_is_hide(ui_obj_t* obj);

void ui_obj_set_size(struct ui_obj_t *obj, ui_coord_t w, ui_coord_t h);
void ui_obj_set_pos(struct ui_obj_t * obj, ui_coord_t x, ui_coord_t y);
void ui_obj_move(struct ui_obj_t * obj, ui_coord_t offx, ui_coord_t offy);
int ui_obj_get_width(struct ui_obj_t *obj);
int ui_obj_get_height(struct ui_obj_t *obj);
bool ui_obj_get_show_area(struct ui_obj_t* obj, ui_area_t* res_area);
void ui_obj_get_area(struct ui_obj_t * obj, ui_area_t* area);

void ui_obj_set_draw(struct ui_obj_t *obj, lv_obj_draw_cb draw_cb);
void ui_obj_draw(struct ui_obj_t * obj);

void ui_obj_sroll(struct ui_obj_t * obj, ui_coord_t offx, ui_coord_t offy);
struct ui_obj_t* ui_obj_search(struct ui_obj_t* obj, ui_point_t *point);
ui_coord_t ui_obj_sroll_y(ui_obj_t * obj);
ui_coord_t ui_obj_sroll_x(ui_obj_t * obj);











#endif
