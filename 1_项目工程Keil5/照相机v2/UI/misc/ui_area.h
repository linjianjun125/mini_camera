#ifndef LV_AREA_H
#define LV_AREA_H

#include <stdint.h>
#include <stdbool.h>

#define LV_MIN(a, b)			((a) < (b) ? (a) : (b))
#define LV_MIN3(a, b, c)		(LV_MIN(LV_MIN(a,b), c))
#define LV_MIN4(a, b, c, d)		(LV_MIN(LV_MIN(a,b), LV_MIN(c,d)))

#define LV_MAX(a, b)			((a) > (b) ? (a) : (b))
#define LV_MAX3(a, b, c)		(LV_MAX(LV_MAX(a,b), c))
#define LV_MAX4(a, b, c, d)		(LV_MAX(LV_MAX(a,b), LV_MAX(c,d)))

#define LV_ABS(x)				((x) > 0 ? (x) : (-(x)))


typedef	int16_t ui_coord_t;

typedef struct {
	ui_coord_t x;
	ui_coord_t y;
} ui_point_t;

typedef struct {
	ui_coord_t x1;
	ui_coord_t y1;
	ui_coord_t x2;
	ui_coord_t y2;
} ui_area_t;

enum 
{
	AREA_ALIGN_CENTER = 0,
	AREA_ALIGN_LEFT_MID,
	AREA_ALIGN_RIGHT_MID,
	AREA_ALIGN_TOP_LEFT,
	AREA_ALIGN_TOP_MID,
	AREA_ALIGN_TOP_RIGHT,
	AREA_ALIGN_BOTTOM_LEFT,
	AREA_ALIGN_BOTTOM_MID,
	AREA_ALIGN_BOTTOM_RIGHT,
};
typedef uint8_t ui_area_align_t;



void area_copy(ui_area_t* dest, const ui_area_t* src);
ui_coord_t area_get_width(const ui_area_t* area_p);
ui_coord_t area_get_height(const ui_area_t* area_p);
void area_set(ui_area_t* area_p, ui_coord_t x1, ui_coord_t y1, ui_coord_t x2, ui_coord_t y2);
void area_set_width(ui_area_t* area_p, ui_coord_t w);
void area_set_height(ui_area_t* area_p, ui_coord_t h);
void area_set_pos(ui_area_t* area_p, ui_coord_t x, ui_coord_t y);
uint32_t area_get_size(const ui_area_t* area_p);
void area_increase(ui_area_t* area, ui_coord_t w_extra, ui_coord_t h_extra);
void area_move(ui_area_t* area, ui_coord_t x_ofs, ui_coord_t y_ofs);
bool area_intersect(ui_area_t* res_p, const ui_area_t* a1_p, const ui_area_t* a2_p);
void area_join(ui_area_t* a_res_p, const ui_area_t* a1_p, const ui_area_t* a2_p);
bool area_is_point_on(const ui_area_t* a_p, const ui_point_t* p_p, ui_coord_t radius);
bool area_is_on(const ui_area_t* a1_p, const ui_area_t* a2_p);
bool area_is_in(const ui_area_t* ain_p, const ui_area_t* aholder_p, ui_coord_t radius);
bool area_is_out(const ui_area_t* aout_p, const ui_area_t* aholder_p, ui_coord_t radius);
bool area_is_equal(const ui_area_t* a, const ui_area_t* b);
void area_align(const ui_area_t* base, ui_area_t* to_align, ui_area_align_t align, ui_coord_t ofs_x, ui_coord_t ofs_y);





#endif

