#ifndef __DRAW_FONT_H
#define __DRAW_FONT_H

#include "sys.h"
#include "ui_draw_graph.h"


enum
{
    Font_Size12 = 12,
    Font_Size16 = 16,
    Font_Size24 = 24,
    Font_Size32 = 32,
};
typedef uint8_t fontSize_t; 

void ui_draw_char(ui_draw_dev_t *dev, int x, int y, char chr, fontSize_t size);
void ui_draw_font(ui_draw_dev_t *dev, int x, int y, char *font, fontSize_t size);
void ui_draw_text(ui_draw_dev_t *dev, int x, int y, char *str, fontSize_t size);
void ui_draw_text_area_align(ui_draw_dev_t *dev, char *str, fontSize_t size, 
					ui_area_t *align_area, ui_area_align_t aliggn, int offx, int offy);


#endif
