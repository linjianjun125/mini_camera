#ifndef __DRAW_GRAPH_H
#define __DRAW_GRAPH_H

#include "sys.h"
#include "ui_draw.h"


void ui_draw_point(ui_draw_dev_t *dev, int x, int y);
void ui_draw_color_point(ui_draw_dev_t *dev, int x, int y, ui_color_t color);
void ui_draw_hline(ui_draw_dev_t *dev, int x, int y, int w);
void ui_draw_vline(ui_draw_dev_t *dev, int x, int y, int h);
void ui_draw_line(ui_draw_dev_t *dev, int x1, int y1, int x2, int y2);
void ui_draw_rect(ui_draw_dev_t *dev, int left, int top, int right, int bottom);
void ui_draw_fill_rect(ui_draw_dev_t *dev, int left, int top, int right, int bottom);


#endif
