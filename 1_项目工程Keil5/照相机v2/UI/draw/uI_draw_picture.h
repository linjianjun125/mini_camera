#ifndef __DRAW_PICTURE_H
#define __DRAW_PICTURE_H

#include "ui_draw_graph.h"
#include "../misc/ui_area.h"


#define JPEG_WBUF_SIZE (6144 + 4096)

void ui_draw_bitmap_area_algin(ui_draw_dev_t *dev, uint8_t *icon, uint16_t width, uint16_t height,
				ui_area_t *algin_area, ui_area_align_t aliggn, int offx, int offy);
uint8_t ui_draw_bmp_area_algin(ui_draw_dev_t *dev, char *f_name, 
				ui_area_t *algin_area, ui_area_align_t aliggn, int offx, int offy);
uint8_t ui_draw_jpeg_area_algin(ui_draw_dev_t *dev, char *f_name, 
				ui_area_t *algin_area, ui_area_align_t aliggn, int offx, int offy);


#endif

















