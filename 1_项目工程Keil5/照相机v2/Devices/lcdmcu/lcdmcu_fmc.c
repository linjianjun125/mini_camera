#include "lcdmcu_fmc.h"
#include "../../system/delay.h"

void lcdmcu_fmc_init(void)
{
	
	/*!< RCC 使能 >!*/
	LCDMCU_FMC_ENABLE();
	
	/*!< GPIO 初始化 >!*/
	config_gpio_init(LCDMCU_CS_GPIO, LCDMCU_CS_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_WR_GPIO, LCDMCU_WR_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_RD_GPIO, LCDMCU_RD_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_RS_GPIO, LCDMCU_RS_PIN, 2, 0, 2, 1);
	/*!< AFIO 初始化 >!*/
	config_afio_init(LCDMCU_CS_GPIO, LCDMCU_CS_PIN, LCDMCU_CS_AF);
	config_afio_init(LCDMCU_WR_GPIO, LCDMCU_WR_PIN, LCDMCU_WR_AF);
	config_afio_init(LCDMCU_RD_GPIO, LCDMCU_RD_PIN, LCDMCU_RD_AF);
	config_afio_init(LCDMCU_RS_GPIO, LCDMCU_RS_PIN, LCDMCU_RS_AF);
	
	/*!< GPIO 初始化 >!*/
	config_gpio_init(LCDMCU_FMC_D0_GPIO, LCDMCU_FMC_D0_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D1_GPIO, LCDMCU_FMC_D1_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D2_GPIO, LCDMCU_FMC_D2_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D3_GPIO, LCDMCU_FMC_D3_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D4_GPIO, LCDMCU_FMC_D4_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D5_GPIO, LCDMCU_FMC_D5_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D6_GPIO, LCDMCU_FMC_D6_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D7_GPIO, LCDMCU_FMC_D7_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D8_GPIO, LCDMCU_FMC_D8_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D9_GPIO, LCDMCU_FMC_D9_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D10_GPIO, LCDMCU_FMC_D10_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D11_GPIO, LCDMCU_FMC_D11_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D12_GPIO, LCDMCU_FMC_D12_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D13_GPIO, LCDMCU_FMC_D13_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D14_GPIO, LCDMCU_FMC_D14_PIN, 2, 0, 2, 1);
	config_gpio_init(LCDMCU_FMC_D15_GPIO, LCDMCU_FMC_D15_PIN, 2, 0, 2, 1);
	/*!< AFIO 初始化 >!*/
	config_afio_init(LCDMCU_FMC_D0_GPIO, LCDMCU_FMC_D0_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D1_GPIO, LCDMCU_FMC_D1_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D2_GPIO, LCDMCU_FMC_D2_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D3_GPIO, LCDMCU_FMC_D3_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D4_GPIO, LCDMCU_FMC_D4_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D5_GPIO, LCDMCU_FMC_D5_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D6_GPIO, LCDMCU_FMC_D6_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D7_GPIO, LCDMCU_FMC_D7_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D8_GPIO, LCDMCU_FMC_D8_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D9_GPIO, LCDMCU_FMC_D9_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D10_GPIO, LCDMCU_FMC_D10_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D11_GPIO, LCDMCU_FMC_D11_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D12_GPIO, LCDMCU_FMC_D12_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D13_GPIO, LCDMCU_FMC_D13_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D14_GPIO, LCDMCU_FMC_D14_PIN, LCDMCU_FMC_AF);
	config_afio_init(LCDMCU_FMC_D15_GPIO, LCDMCU_FMC_D15_PIN, LCDMCU_FMC_AF);
	
	
    /* 设置BCR寄存器 */
	LCD_FMC_BCRX = 0X00000000;  		// BCR寄存器清零
    LCD_FMC_BCRX |= 1 << 12;   			// 存储器写使能
    LCD_FMC_BCRX |= 1 << 14;    		// 读写使用不同的时序
    LCD_FMC_BCRX |= 1 << 4;     		// 存储器数据宽度为16bit

    /* 读时序控制寄存器 */
	LCD_FMC_BTRX = 0X00000000;  		// BTR寄存器清零
    LCD_FMC_BTRX |= 0 << 28;    		// 模式A
    LCD_FMC_BTRX |= 15 << 0;    		// 地址建立时间(ADDSET)为15个fmc_ker_ck 1/220M = 4.5ns * 15 = 67.5ns
    LCD_FMC_BTRX |= 78 << 8;    		// 数据保存时间(DATAST)为78个fmc_ker_ck = 4.5ns * 78 = 351ns

    /* 写时序控制寄存器 */
	LCD_FMC_BWTRX = 0X00000000; 		// BWTR寄存器清零
    LCD_FMC_BWTRX |= 0 << 28;   		// 模式A
    LCD_FMC_BWTRX |= 15 << 0;   		// 地址建立时间(ADDSET)为15个fmc_ker_ck = 4.5ns * 15 = 67.5n
    LCD_FMC_BWTRX |= 15 << 8;   		// 数据保存时间(DATAST)为15个fmc_ker_ck = 4.5ns * 15 = 67.5n

    /* 使能BANK,区域x */
    LCD_FMC_BCRX |= 1 << 0;     		// 使能BANK，区域x
    LCD_FMC_BCRX |= (uint32_t)1 << 31;  // 使能FMC
	
	sys_delay_ms(10);
}











// 发数据
void lcd_wr_data(volatile uint16_t data)
{
	data = data; 
    LCD->LCD_RAM = data;
}

// 发寄存器指令
void lcd_wr_reg(volatile uint16_t regno)
{
	regno = regno; 
    LCD->LCD_REG = regno; 
}


// LCD读数据
uint16_t lcd_rd_data(void)
{
    volatile uint16_t ram;  /* 防止被优化 */
    ram = LCD->LCD_RAM;
    return ram;
}



















