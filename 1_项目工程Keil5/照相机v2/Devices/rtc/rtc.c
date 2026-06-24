#include "rtc.h"
#include "../../system/debug.h"
#include "../../system/delay.h"

static uint32_t rtc_read_bkr(uint32_t bkrx);             // 读后备寄存器
static void rtc_write_bkr(uint32_t bkrx, uint32_t data); // 写后备寄存器
static uint8_t _rtc_init(uint8_t mode);


/**
 * @brief   RTC初始化
 * @param   无
 * @retval  0,成功 1,失败
 */
uint8_t rtc_init(void)
{
	
    PWR->CR1 |= 1 << 8; 					// DBP=1,后备区域写使能
    uint16_t bkpflag = rtc_read_bkr(0); 	// 读取BKP0的值
	
	/*!< 第一次配置 >!*/
    if (bkpflag != 0X5050 || bkpflag != 0X5051) 
    {
		_rtc_init(0);
    }
	
	
	/*!< 判断RCC是否正常>!*/
	int retry = 10;     
	uint16_t ssr = RTC->SSR; 
	while(RTC->SSR == ssr && retry) 
	{
		sys_delay_ms(10);
		retry--;
	}
	if(retry <= 0)
	{
		rtc_write_bkr(0, 0XFFFF); 	// 标记错误的值
		RCC->BDCR = 1 << 16;      	// 复位BDCR
		sys_delay_ms(10);
		RCC->BDCR = 0; 				// 结束复位
		printf("[error] RTC初始化失败\n");
		return 1;
	}
	else{
		printf("[info] RTC初始化成功\n");
	
	}
	
    return 0;
}



/**
 * @brief   RTC初始化(切换LSE\LSI时间丢失)
 * @param   mode:0,使用的是LSE(BKP0==0X5050)
 *				 1,使用的是LSI(BKP0==0X5051)
 * @retval  0,成功 1,失败 2,进入RTC初始化模式失败 
 */
static uint8_t _rtc_init(uint8_t mode)
{
	int retry = 200;
	
	/*!< RCC 初始化 >!*/
	if(mode == 1)
	{
		printf("[info] 内部时钟源\n");
		RCC->CSR |= 1 << 0; 				// LSI使能
		while (!(RCC->CSR & 0x02)); 		// 等待LSI就绪
	}
	else
	{
		RCC->BDCR |= 1 << 0;				// LSE使能
		while((RCC->BDCR & 0X02) == 0) 		// 等待LSE准备好
        {
			if(retry < 0) return 1;
            retry--;
            sys_delay_ms(5);
        }
		printf("[info] 外部时钟源\n");
	}
	uint8_t temp = (mode == 1) ? 1 : 2;
	RCC->BDCR &= ~(3 << 8); 
	RCC->BDCR |= temp << 8; 		// 选择LSI/LSE,作为RTC时钟
	RCC->BDCR |= 1 << 15;  			// 使能RTC时钟
	
	
	/*!< RTC 初始化 >!*/
	RTC->WPR = 0xCA;				// 关闭RTC寄存器写保护
	RTC->WPR = 0x53;				// 关闭RTC寄存器写保护
	RTC->CR = 0;
	if (rtc_init_mode())
	{
		rtc_write_bkr(0, 0XFFFF); 	// 标记错误的值
		return 2;      		
	}
	RTC->PRER = 0XFF;        		// RTC同步分频系数(0~7FFF),必须先设置同步分频,再设置异步分频,Frtc=Fclks/((Sprec+1)*(Asprec+1))
	RTC->PRER |= 0X7F << 16; 		// RTC异步分频系数(1~0X7F)
	RTC->CR &= ~(1 << 6);    		// RTC设置为,24小时格式
	RTC->ISR &= ~(1 << 7);   		// 退出RTC初始化模式
	RTC->WPR = 0xFF;         		// 使能RTC寄存器写保护
	
	
	uint16_t bkpflag = (mode == 1) ? 0x5051 : 0x5050;
	rtc_write_bkr(0, bkpflag);
	
	return 0;
}





/**
 * @brief   RTC进入初始化模式
 * @param   无
 * @retval  0,成功;1,失败;
 */
uint8_t rtc_init_mode(void)
{
    if (RTC->ISR & (1 << 6))
        return 0;
	
	/* 进入RTC初始化模式 */
    RTC->ISR |= 1 << 7; 
	int retry = 0XFFFFF;
    while ((RTC->ISR & (1 << 6)) == 0x00)
    {
        retry--; 
		if(retry < 0) return 1;
    }

    return 0; 
}

/**
 * @brief   等待RSF同步
 * @param   无
 * @retval  0,成功;1,失败;
 */
uint8_t rtc_wait_synchro(void)
{
    /* 关闭RTC寄存器写保护 */
    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;
	
	 /* 清除RSF位 */
    RTC->ISR &= ~(1 << 5);
	int retry = 0XFFFFF;
    while ((RTC->ISR & (1 << 5)) != 0x00)
    {
		retry--; 
		if(retry < 0) return 1;
    }

	/* 使能RTC寄存器写保护 */
    RTC->WPR = 0xFF; 
	
    return 0;
}


/**
 * @brief   RTC写入后备区域SRAM
 * @param   bkrx : 后备区寄存器编号,范围:0~31
 * @param   data : 要写入的数据,32位长度
 * @retval  无
 */
static void rtc_write_bkr(uint32_t bkrx, uint32_t data)
{
    uint32_t temp = 0;
    temp = RTC_BASE + 0x50 + bkrx * 4;
    (*(uint32_t *)temp) = data;
}

/**
 * @brief   RTC读取后备区域SRAM
 * @param   bkrx : 后备区寄存器编号,范围:0~31
 * @retval  读取到的值
 */
static uint32_t rtc_read_bkr(uint32_t bkrx)
{
    uint32_t temp = 0;
    temp = RTC_BASE + 0x50 + bkrx * 4;
    return (*(uint32_t *)temp); /* 返回读取到的值 */
}


/**
 * @brief       十进制转换为BCD码
 * @param       val : 要转换的十进制数 
 * @retval      BCD码
 */
uint8_t rtc_dec2bcd(uint8_t val)
{
    uint8_t bcdhigh = 0;

    while (val >= 10)
    {
        bcdhigh++;
        val -= 10;
    }

    return ((uint8_t)(bcdhigh << 4) | val);
}

/**
 * @brief       BCD码转换为十进制数据
 * @param       val : 要转换的BCD码 
 * @retval      十进制数据
 */
uint8_t rtc_bcd2dec(uint8_t val)
{
    uint8_t temp = 0;
    temp = (val >> 4) * 10;
    return (temp + (val & 0X0F));
}


