#include "ui_area.h"



static bool lv_point_within_circle(const ui_area_t* area, const ui_point_t* p);


/**
 * Copy an area
 * @param dest pointer to the destination area
 * @param src pointer to the source area
 */
void area_copy(ui_area_t* dest, const ui_area_t* src)
{
	dest->x1 = src->x1;
	dest->y1 = src->y1;
	dest->x2 = src->x2;
	dest->y2 = src->y2;
}

/**
 * Get the width of an area
 * @param area_p pointer to an area
 * @return the width of the area (if x1 == x2 -> width = 1)
 */
ui_coord_t area_get_width(const ui_area_t* area_p)
{
	return (ui_coord_t)(area_p->x2 - area_p->x1 + 1);
}

/**
 * Get the height of an area
 * @param area_p pointer to an area
 * @return the height of the area (if y1 == y2 -> height = 1)
 */
ui_coord_t area_get_height(const ui_area_t* area_p)
{
	return (ui_coord_t)(area_p->y2 - area_p->y1 + 1);
}

/**
* Initialize an area
* @param area_p pointer to an area
* @param x1 left coordinate of the area
* @param y1 top coordinate of the area
* @param x2 right coordinate of the area
* @param y2 bottom coordinate of the area
*/
void area_set(ui_area_t* area_p, ui_coord_t x1, ui_coord_t y1, ui_coord_t x2, ui_coord_t y2)
{
	area_p->x1 = x1;
	area_p->y1 = y1;
	area_p->x2 = x2;
	area_p->y2 = y2;
}

/**
 * Set the width of an area
 * @param area_p pointer to an area
 * @param w the new width of the area (w == 1 makes x1 == x2)
 */
void area_set_width(ui_area_t* area_p, ui_coord_t w)
{
	area_p->x2 = area_p->x1 + w - 1;
}

/**
 * Set the height of an area
 * @param area_p pointer to an area
 * @param h the new height of the area (h == 1 makes y1 == y2)
 */
void area_set_height(ui_area_t* area_p, ui_coord_t h)
{
	area_p->y2 = area_p->y1 + h - 1;
}

/**
 * Set the position of an area (width and height will be kept)
 * @param area_p pointer to an area
 * @param x the new x coordinate of the area
 * @param y the new y coordinate of the area
 */
void area_set_pos(ui_area_t* area_p, ui_coord_t x, ui_coord_t y)
{
	ui_coord_t w = area_get_width(area_p);
	ui_coord_t h = area_get_height(area_p);
	area_p->x1 = x;
	area_p->y1 = y;
	area_set_width(area_p, w);
	area_set_height(area_p, h);
}

/**
 * Return with area of an area (x * y)
 * @param area_p pointer to an area
 * @return size of area
 */
uint32_t area_get_size(const ui_area_t* area_p)
{
	uint32_t size;

	size = (uint32_t)(area_p->x2 - area_p->x1 + 1) * (area_p->y2 - area_p->y1 + 1);

	return size;
}

void area_increase(ui_area_t* area, ui_coord_t w_extra, ui_coord_t h_extra)
{
	area->x1 -= w_extra;
	area->x2 += w_extra;
	area->y1 -= h_extra;
	area->y2 += h_extra;
}

void area_move(ui_area_t* area, ui_coord_t x_ofs, ui_coord_t y_ofs)
{
	area->x1 += x_ofs;
	area->x2 += x_ofs;
	area->y1 += y_ofs;
	area->y2 += y_ofs;
}

/**
 * Get the common parts of two areas
 * @param res_p pointer to an area, the result will be stored here
 * @param a1_p pointer to the first area
 * @param a2_p pointer to the second area
 * @return false: the two area has NO common parts, res_p is invalid
 */
bool area_intersect(ui_area_t* res_p, const ui_area_t* a1_p, const ui_area_t* a2_p)
{
	/*Get the smaller area from 'a1_p' and 'a2_p'*/
	res_p->x1 = LV_MAX(a1_p->x1, a2_p->x1);
	res_p->y1 = LV_MAX(a1_p->y1, a2_p->y1);
	res_p->x2 = LV_MIN(a1_p->x2, a2_p->x2);
	res_p->y2 = LV_MIN(a1_p->y2, a2_p->y2);

	/*If x1 or y1 greater than x2 or y2 then the areas union is empty*/
	bool union_ok = true;
	if ((res_p->x1 > res_p->x2) || (res_p->y1 > res_p->y2)) {
		union_ok = false;
	}

	return union_ok;
}

/**
 * Join two areas into a third which involves the other two
 * @param res_p pointer to an area, the result will be stored here
 * @param a1_p pointer to the first area
 * @param a2_p pointer to the second area
 */
void area_join(ui_area_t* a_res_p, const ui_area_t* a1_p, const ui_area_t* a2_p)
{
	a_res_p->x1 = LV_MIN(a1_p->x1, a2_p->x1);
	a_res_p->y1 = LV_MIN(a1_p->y1, a2_p->y1);
	a_res_p->x2 = LV_MAX(a1_p->x2, a2_p->x2);
	a_res_p->y2 = LV_MAX(a1_p->y2, a2_p->y2);
}

/**
 * Check if a point is on an area
 * @param a_p pointer to an area
 * @param p_p pointer to a point
 * @param radius radius of area (e.g. for rounded rectangle)
 * @return false:the point is out of the area
 */
bool area_is_point_on(const ui_area_t* a_p, const ui_point_t* p_p, ui_coord_t radius)
{
	/*First check the basic area*/
	bool is_on_rect = false;
	if ((p_p->x >= a_p->x1 && p_p->x <= a_p->x2) && ((p_p->y >= a_p->y1 && p_p->y <= a_p->y2))) {
		is_on_rect = true;
	}
	if (!is_on_rect)
		return false;
	/*Now handle potential rounded rectangles*/
	if (radius <= 0) {
		/*No radius, it is within the rectangle*/
		return true;
	}

	ui_coord_t w = area_get_width(a_p) / 2;
	ui_coord_t h = area_get_height(a_p) / 2;
	ui_coord_t max_radius = LV_MIN(w, h);
	if (radius > max_radius)
		radius = max_radius;

	/*Check if it's in one of the corners*/
	ui_area_t corner_area;
	/*Top left*/
	corner_area.x1 = a_p->x1;
	corner_area.x2 = a_p->x1 + radius;
	corner_area.y1 = a_p->y1;
	corner_area.y2 = a_p->y1 + radius;
	if (area_is_point_on(&corner_area, p_p, 0)) {
		corner_area.x2 += radius;
		corner_area.y2 += radius;
		return lv_point_within_circle(&corner_area, p_p);
	}
	/*Bottom left*/
	corner_area.y1 = a_p->y2 - radius;
	corner_area.y2 = a_p->y2;
	if (area_is_point_on(&corner_area, p_p, 0)) {
		corner_area.x2 += radius;
		corner_area.y1 -= radius;
		return lv_point_within_circle(&corner_area, p_p);
	}
	/*Bottom right*/
	corner_area.x1 = a_p->x2 - radius;
	corner_area.x2 = a_p->x2;
	if (area_is_point_on(&corner_area, p_p, 0)) {
		corner_area.x1 -= radius;
		corner_area.y1 -= radius;
		return lv_point_within_circle(&corner_area, p_p);
	}
	/*Top right*/
	corner_area.y1 = a_p->y1;
	corner_area.y2 = a_p->y1 + radius;
	if (area_is_point_on(&corner_area, p_p, 0)) {
		corner_area.x1 -= radius;
		corner_area.y2 += radius;
		return lv_point_within_circle(&corner_area, p_p);
	}
	/*Not within corners*/
	return true;
}

/**
 * Check if two area has common parts
 * @param a1_p pointer to an area.
 * @param a2_p pointer to an other area
 * @return false: a1_p and a2_p has no common parts
 */
bool area_is_on(const ui_area_t* a1_p, const ui_area_t* a2_p)
{
	if ((a1_p->x1 <= a2_p->x2) && (a1_p->x2 >= a2_p->x1) && (a1_p->y1 <= a2_p->y2) && (a1_p->y2 >= a2_p->y1)) 
	{
		return true;
	}
	else 
	{
		return false;
	}
}

/**
 * Check if an area is fully on an other
 * @param ain_p pointer to an area which could be in 'aholder_p'
 * @param aholder_p pointer to an area which could involve 'ain_p'
 * @param radius radius of `aholder_p` (e.g. for rounded rectangle)
 * @return true: `ain_p` is fully inside `aholder_p`
 */
bool area_is_in(const ui_area_t* ain_p, const ui_area_t* aholder_p, ui_coord_t radius)
{
	bool is_in = false;

	if (ain_p->x1 >= aholder_p->x1 && ain_p->y1 >= aholder_p->y1 && ain_p->x2 <= aholder_p->x2 &&
		ain_p->y2 <= aholder_p->y2) {
		is_in = true;
	}

	if (!is_in) 
		return false;
	if (radius == 0) 
		return true;

	/*Check if the corner points are inside the radius or not*/
	ui_point_t p;

	p.x = ain_p->x1;
	p.y = ain_p->y1;
	if (area_is_point_on(aholder_p, &p, radius) == false) 
		return false;

	p.x = ain_p->x2;
	p.y = ain_p->y1;
	if (area_is_point_on(aholder_p, &p, radius) == false) 
		return false;

	p.x = ain_p->x1;
	p.y = ain_p->y2;
	if (area_is_point_on(aholder_p, &p, radius) == false) 
		return false;

	p.x = ain_p->x2;
	p.y = ain_p->y2;
	if (area_is_point_on(aholder_p, &p, radius) == false) 
		return false;

	return true;
}

/**
 * Check if an area is fully out of an other
 * @param aout_p pointer to an area which could be in 'aholder_p'
 * @param aholder_p pointer to an area which could involve 'ain_p'
 * @param radius radius of `aholder_p` (e.g. for rounded rectangle)
 * @return true: `aout_p` is fully outside `aholder_p`
 */
bool area_is_out(const ui_area_t* aout_p, const ui_area_t* aholder_p, ui_coord_t radius)
{
	if (aout_p->x2 < aholder_p->x1 || aout_p->y2 < aholder_p->y1 || 
		aout_p->x1 > aholder_p->x2 || aout_p->y1 > aholder_p->y2) 
	{
		return true;
	}

	if (radius == 0) return false;

	/*Check if the corner points are outside the radius or not*/
	ui_point_t p;

	p.x = aout_p->x1;
	p.y = aout_p->y1;
	if (area_is_point_on(aholder_p, &p, radius)) 
		return false;

	p.x = aout_p->x2;
	p.y = aout_p->y1;
	if (area_is_point_on(aholder_p, &p, radius)) 
		return false;

	p.x = aout_p->x1;
	p.y = aout_p->y2;
	if (area_is_point_on(aholder_p, &p, radius)) 
		return false;

	p.x = aout_p->x2;
	p.y = aout_p->y2;
	if (area_is_point_on(aholder_p, &p, radius)) 
		return false;

	return true;
}

bool area_is_equal(const ui_area_t* a, const ui_area_t* b)
{
	return a->x1 == b->x1 && a->x2 == b->x2 && a->y1 == b->y1 && a->y2 == b->y2;
}

/**
 * Align an area to an other
 * @param base an are where the other will be aligned
 * @param to_align the area to align
 * @param align `LV_ALIGN_...`
 * @param res x/y coordinates where `to_align` align area should be placed
 */
void area_align(const ui_area_t* base, ui_area_t* to_align, ui_area_align_t align, ui_coord_t ofs_x, ui_coord_t ofs_y)
{

	ui_coord_t x;
	ui_coord_t y;
	switch (align)
	{
	case AREA_ALIGN_CENTER:
		x = area_get_width(base) / 2 - area_get_width(to_align) / 2;
		y = area_get_height(base) / 2 - area_get_height(to_align) / 2;
		break;

	case AREA_ALIGN_TOP_LEFT:
		x = 0;
		y = 0;
		break;

	case AREA_ALIGN_TOP_MID:
		x = area_get_width(base) / 2 - area_get_width(to_align) / 2;
		y = 0;
		break;

	case AREA_ALIGN_TOP_RIGHT:
		x = area_get_width(base) - area_get_width(to_align);
		y = 0;
		break;

	case AREA_ALIGN_BOTTOM_LEFT:
		x = 0;
		y = area_get_height(base) - area_get_height(to_align);
		break;

	case AREA_ALIGN_BOTTOM_MID:
		x = area_get_width(base) / 2 - area_get_width(to_align) / 2;
		y = area_get_height(base) - area_get_height(to_align);
		break;

	case AREA_ALIGN_BOTTOM_RIGHT:
		x = area_get_width(base) - area_get_width(to_align);
		y = area_get_height(base) - area_get_height(to_align);
		break;

	case AREA_ALIGN_LEFT_MID:
		x = 0;
		y = area_get_height(base) / 2 - area_get_height(to_align) / 2;
		break;

	case AREA_ALIGN_RIGHT_MID:
		x = area_get_width(base) - area_get_width(to_align);
		y = area_get_height(base) / 2 - area_get_height(to_align) / 2;
		break;
	default:
		x = 0;
		y = 0;
		break;
	}

	x += base->x1;
	y += base->y1;

	ui_coord_t w = area_get_width(to_align);
	ui_coord_t h = area_get_height(to_align);
	to_align->x1 = x + ofs_x;
	to_align->y1 = y + ofs_y;
	to_align->x2 = to_align->x1 + w - 1;
	to_align->y2 = to_align->y1 + h - 1;
}



static bool lv_point_within_circle(const ui_area_t* area, const ui_point_t* p)
{
	ui_coord_t r = (area->x2 - area->x1) / 2;

	/*Circle center*/
	ui_coord_t cx = area->x1 + r;
	ui_coord_t cy = area->y1 + r;

	/*Simplify the code by moving everything to (0, 0)*/
	ui_coord_t px = p->x - cx;
	ui_coord_t py = p->y - cy;

	uint32_t r_sqrd = r * r;
	uint32_t dist = (px * px) + (py * py);

	if (dist <= r_sqrd)
		return true;
	else
		return false;
}
