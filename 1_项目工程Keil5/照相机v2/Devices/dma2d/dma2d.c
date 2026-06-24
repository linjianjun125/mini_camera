#include "dma2d.h"
#include "../../system/debug.h"
#include "../../system/delay.h"




/******************************************************************************************
 *                                          DMA2D传输
 *****************************************************************************************/
uint8_t dma2d_conversion_init(uint16_t width, uint16_t height)
{
	/*!< RCC 初始化 >!*/
    RCC->AHB3ENR 	|= 1 << 4;     	// 使能DMA2D时钟
    RCC->AHB3RSTR 	|= 1 << 4;    	// 复位DMA2D
    RCC->AHB3RSTR 	&= ~(1 << 4); 	// 结束复位
	
	/*!< DMA2D 功能配置>!*/
	DMA2D->IFCR    	|= 1 << 1;      // 清除传输完成标志
	DMA2D->CR		 = 0;			// 清除配置
    DMA2D->CR      	|= 1 << 16;    	// 存储器到存储器并执行PFC模式
	
	/*!< DMA2D 输入输出 >!*/
	DMA2D->NLR = 0;
	DMA2D->NLR |= (width << 16); 	// 输入每行像素数
	DMA2D->NLR |= (height << 0); 	// 输入行数
	
	DMA2D->FGPFCCR 	|= 2 << 0;		// 输入格式
	DMA2D->FGPFCCR  |= 1 << 21;		// 1:交换RB
	DMA2D->FGOR = 0;               	// 输入行偏移(前景层)
	//DMA2D->FGMAR = (uint32_t)psour; // 输入地址(前景层)	
	
	DMA2D->OPFCCR  	|= 1 << 0;		// 输出格式
	DMA2D->OPFCCR  	|= 1 << 21;		// 1:交换RB
	DMA2D->OOR = 0; 				// 输出行偏移
    //DMA2D->OMAR = (uint32_t)pdst;	// 输出地址

	//DMA2D->CR |= 1 << 0;
	
    return 0;
}

uint8_t dma2d_conversion_start(uint32_t psour, uint32_t pdst)
{
	uint32_t timeout = 0;
	
	DMA2D->FGMAR = (uint32_t)psour; // 输入地址(前景层)	
	DMA2D->OMAR  = (uint32_t)pdst;	// 输出地址
	DMA2D->CR 	|= 1 << 0;			// 使能
	
    while ((DMA2D->ISR & (1 << 1)) == 0)
    {
        timeout++;
        if (timeout > 0X3FFFFFF){
            printf("[error] dma2d_conversion 传输失败\n");
            break;
        }
    }
	DMA2D->IFCR	|= 1 << 1;      // 清除传输完成标志
	
    if (timeout > 0X3FFFFFF)
        return 1;

	return 0;
}

