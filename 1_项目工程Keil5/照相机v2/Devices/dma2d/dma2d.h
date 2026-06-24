#ifndef PICTURE_DMA_H
#define PICYURE_DMA_H

#include "sys.h"
#include "sys.h"


uint8_t dma2d_conversion_init(uint16_t width, uint16_t height);
uint8_t dma2d_conversion_start(uint32_t psour, uint32_t pdst);


#endif
