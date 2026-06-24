#include "camera_dma.h"



void camera_dma_init(uint8_t mode)
{
    uint8_t size;

    /*!< RCC 使能 >!*/
    CAMERA_DMA_ENABLE();

    /*!< DMAMUX 初始化 >!*/
    CAMERA_DMAMUX->CCR[CAMERA_DMAMUX_Stream] = CAMERA_DMAMUX_Channel & 0XFF; // 使能DMAMUX请求通道--LCD_DMAMUX_Channel

    /*!< DMA 初始化 >!*/
    size = (CAMERA_DMA_Stream % 4) * 6 + ((CAMERA_DMA_Stream % 4) / 2) * 4;
    CAMERA_DMA->IFCR[CAMERA_DMA_Stream / 4] |= (uint32_t)0X3D << size; // 清空(111101)中断标志--CAMERA_DMA_Stream

    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR = 0; 			// 先全部复位CR寄存器值
    while (CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR & 0X01); // 等待DMA_Stream可配置
	
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 0 << 6;  	// 外设到存储器模式
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= mode << 8;  // 0;非循环模式 1;循环模式
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 0 << 9;  	// 外设模式-非增量模式
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 1 << 10; 	// 存储器模式-增量模式
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 2 << 11; 	// 外设数据长度-32位
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 2 << 13; 	// 存储器数据长度-32位
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 2 << 16; 	// 高等优先级
	CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= mode << 18; // 0;不开启双缓冲 1;开启双缓冲
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 0 << 21; 	// 外设突发单次传输
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 0 << 23; 	// 存储器突发单次传输
	CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 1 << 4; 	// 开启传输完成中断
	
	CAMERA_DMA->Stream[CAMERA_DMA_Stream].PAR = (uint32_t)&DCMI->DR;  	// 外设地址
//	CAMERA_DMA->Stream[CAMERA_DMA_Stream].M0AR = 0;   					// 存储器0地址	
//	CAMERA_DMA->Stream[CAMERA_DMA_Stream].M1AR = 0;   					// 存储器1地址
	
    config_nvic_init(2, 0, DMA1_Stream1_IRQn);

}


void (*camera_dma_rx_callback)(void);
void DMA1_Stream1_IRQHandler(void)
{
    if (DMA1->LISR & (1 << 11)) 			// DMA1_Steam1,传输完成标志
    {
		DMA1->LIFCR |= 1 << 11; 			// 清除传输完成中断
		if(camera_dma_rx_callback != NULL)
			camera_dma_rx_callback();   
        SCB_CleanInvalidateDCache();    	// 清除无效的D-Cache
    }
}

void camera_dma_start(uint32_t mar0, uint32_t mar1, uint16_t num)
{
	// 清空(111101)中断标志--CAMERA_DMA_Stream
    int size = (CAMERA_DMA_Stream % 4) * 6 + ((CAMERA_DMA_Stream % 4) / 2) * 4;
    CAMERA_DMA->IFCR[CAMERA_DMA_Stream / 4] |= (uint32_t)0X3D << size; 
	
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR &= ~(1 << 0); 		// 关闭DMA传输
    while (CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR & 0X1); 	// 确保DMA可以被设置

    CAMERA_DMA->Stream[CAMERA_DMA_Stream].M0AR = mar0;   		// 存储器0地址
	CAMERA_DMA->Stream[CAMERA_DMA_Stream].M1AR = mar1;   		// 存储器1地址
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].NDTR = num;   		// 数据量大小
	
	SCB_CleanInvalidateDCache();    							// 清除无效的D-Cache
    CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR |= 1 << 0; 		// 开启DMA传输
}


void camera_dma_stop(void)
{
	CAMERA_DMA->Stream[CAMERA_DMA_Stream].CR &= ~(1 << 0); 		// 关闭DMA传输
}









