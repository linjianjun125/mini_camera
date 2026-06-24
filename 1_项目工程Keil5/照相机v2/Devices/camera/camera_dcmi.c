#include "camera_dcmi.h"
#include "camera_ov5640.h"

void camera_dcmi_init(void)
{
    
	/*!< RCC初始化 >!*/
    CAMERA_DCMI_ENABLE();
	
	/*!< GPIO初始化 >!*/
	config_gpio_init(CAMERA_DCMI_HSYNC_GPIO, CAMERA_DCMI_HSYNC_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_VSYNC_GPIO, CAMERA_DCMI_VSYNC_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_PCLK_GPIO, CAMERA_DCMI_PCLK_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D0_GPIO, CAMERA_DCMI_D0_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D1_GPIO, CAMERA_DCMI_D1_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D2_GPIO, CAMERA_DCMI_D2_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D3_GPIO, CAMERA_DCMI_D3_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D4_GPIO, CAMERA_DCMI_D4_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D5_GPIO, CAMERA_DCMI_D5_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D6_GPIO, CAMERA_DCMI_D6_PIN, 2, 0, 2, 1);
	config_gpio_init(CAMERA_DCMI_D7_GPIO, CAMERA_DCMI_D7_PIN, 2, 0, 2, 1);
	
	/*!< AFIO初始化 >!*/
	config_afio_init(CAMERA_DCMI_HSYNC_GPIO, CAMERA_DCMI_HSYNC_PIN, 13);
	config_afio_init(CAMERA_DCMI_VSYNC_GPIO, CAMERA_DCMI_VSYNC_PIN, 13);
	config_afio_init(CAMERA_DCMI_PCLK_GPIO, CAMERA_DCMI_PCLK_PIN, 13);
	config_afio_init(CAMERA_DCMI_D0_GPIO, CAMERA_DCMI_D0_PIN, 13);
	config_afio_init(CAMERA_DCMI_D1_GPIO, CAMERA_DCMI_D1_PIN, 13);
	config_afio_init(CAMERA_DCMI_D2_GPIO, CAMERA_DCMI_D2_PIN, 13);
	config_afio_init(CAMERA_DCMI_D3_GPIO, CAMERA_DCMI_D3_PIN, 13);
	config_afio_init(CAMERA_DCMI_D4_GPIO, CAMERA_DCMI_D4_PIN, 13);
	config_afio_init(CAMERA_DCMI_D5_GPIO, CAMERA_DCMI_D5_PIN, 13);
	config_afio_init(CAMERA_DCMI_D6_GPIO, CAMERA_DCMI_D6_PIN, 13);
	config_afio_init(CAMERA_DCMI_D7_GPIO, CAMERA_DCMI_D7_PIN, 13);


    /*!< DCMI初始化 >!*/
    DCMI->IER = 0x0;
    DCMI->ICR = 0x1F;
    DCMI->ESCR = 0x0;
    DCMI->ESUR = 0x0;
    DCMI->CWSTRTR = 0x0;
    DCMI->CWSIZER = 0x0;
	uint32_t tempreg = 0;
    tempreg |= 0 << 1;      // 连续模式
    tempreg |= 0 << 2;      // 全帧捕获
    tempreg |= 0 << 4;      // 硬件同步HSYNC,VSYNC
    tempreg |= 1 << 5;      // PCLK 上升沿有效
    tempreg |= 0 << 6;      // HSYNC 低电平有效
    tempreg |= 0 << 7;      // VSYNC 低电平有效
    tempreg |= 0 << 8;      // 捕获所有的帧
    tempreg |= 0 << 10;     // 8位数据格式
	DCMI->CR = tempreg;     // 设置CR寄存器
	
	
	/*!< DCMI-中断初始化 >!*/
    DCMI->IER |= 1 << 0;
    config_nvic_init(2, 0, DCMI_IRQn);
}


// DCMI中断服务函数
void (*camera_dcmi_callback)(void);	
void DCMI_IRQHandler(void)
{
    if (DCMI->MISR & 0X01)      			// 捕获到一帧图像
    {
		if(camera_dcmi_callback !=	NULL)
			camera_dcmi_callback();
		SCB_CleanInvalidateDCache();    	// 清除无效的D-Cache
        DCMI->ICR |= 1 << 0;    			// 清除帧中断
    }
}



void camera_dcmi_start(void)
{
	DCMI->CR  |= 1 << 14;     	// DCMI使能
	DCMI->ICR |= 1 << 0;    	// 清除帧中断
	DCMI->CR  |= 1 << 0;  		// DCMI捕获使能
}




void camera_dcmi_stop(void)
{
    DCMI->CR &= ~(1 << 0);     // DCMI捕获关闭
	while (DCMI->CR & 0X01);   // 等待传输结束
}















