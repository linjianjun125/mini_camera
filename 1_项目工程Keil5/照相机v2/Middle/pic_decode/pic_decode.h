#ifndef __DRAW_PICTURE_H
#define __DRAW_PICTURE_H

#include "sys.h"
#include "lcdrgb_draw_dev.h"

#define JPEG_WBUF_SIZE (6144 + 4096)


uint8_t drawJPEG(lcdrgb_draw_dev_t *dev, char *filename);
uint8_t drawBMP(lcdrgb_draw_dev_t *dev, char *filename);
uint8_t drawPNG(lcdrgb_draw_dev_t *dev, char *filename);

uint8_t drawAreaBMP(lcdrgb_draw_dev_t *dev, char *filename, int x, int y, uint16_t bgcolor);












#endif
