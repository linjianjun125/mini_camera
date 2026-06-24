#ifndef __CAMERA_DMA_H
#define __CAMERA_DMA_H


#include "sys.h"
#include "sys.h"



#define CAMERA_DMA_ENABLE()        do{SYS_RCC_DMA1_EN();}while(0)
#define CAMERA_DMA                 SYS_DMA1            // DMA1
#define CAMERA_DMA_Stream          (1)                 // DMA1通道1

#define CAMERA_DMAMUX              SYS_DMAMUX1         	// DMAMUX1
#define CAMERA_DMAMUX_Stream       (1)             		// DMA对应的DMAMUX通道
#define CAMERA_DMAMUX_Channel      (75)                	// DMAMUX外部链接线DCMI


void camera_dma_init(uint8_t mode);
void camera_dma_start(uint32_t mar0, uint32_t mar1, uint16_t ndtr);
void camera_dma_stop(void);
extern void (*camera_dma_rx_callback)(void);	/* DCMI_DMA中断服务函数,接收回调函数指针*/
















#endif

