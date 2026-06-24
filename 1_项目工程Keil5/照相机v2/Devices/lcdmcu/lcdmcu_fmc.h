#ifndef __LCDMCU_FMC_H
#define __LCDMCU_FMC_H


#include "sys.h"
#include "sys.h"



/*!< 使能 >!*/
#define LCDMCU_FMC_ENABLE()       		do{ConfigRCC_GPIOD_EN();ConfigRCC_GPIOE_EN();SYS_RCC_FMC_EN();}while(0)

#define LCDMCU_CS_GPIO           GPIOD			// 片选
#define LCDMCU_WR_GPIO           GPIOD			// 读/写
#define LCDMCU_RD_GPIO           GPIOD			// 读数据
#define LCDMCU_RS_GPIO           GPIOE			// 读寄存器
#define LCDMCU_CS_PIN            ConfigIO_Pin7
#define LCDMCU_WR_PIN            ConfigIO_Pin5
#define LCDMCU_RD_PIN            ConfigIO_Pin4
#define LCDMCU_RS_PIN            ConfigIO_Pin3
#define LCDMCU_CS_AF           	12
#define LCDMCU_WR_AF            12
#define LCDMCU_RD_AF            12
#define LCDMCU_RS_AF            12

/*!< GPIO >!*/
#define LCDMCU_FMC_D0_GPIO           	GPIOD
#define LCDMCU_FMC_D1_GPIO           	GPIOD
#define LCDMCU_FMC_D2_GPIO           	GPIOD
#define LCDMCU_FMC_D3_GPIO           	GPIOD
#define LCDMCU_FMC_D4_GPIO           	GPIOD
#define LCDMCU_FMC_D5_GPIO           	GPIOD
#define LCDMCU_FMC_D6_GPIO           	GPIOD
#define LCDMCU_FMC_D7_GPIO           	GPIOE
#define LCDMCU_FMC_D8_GPIO           	GPIOE
#define LCDMCU_FMC_D9_GPIO           	GPIOE
#define LCDMCU_FMC_D10_GPIO           	GPIOE
#define LCDMCU_FMC_D11_GPIO           	GPIOE
#define LCDMCU_FMC_D12_GPIO           	GPIOE
#define LCDMCU_FMC_D13_GPIO           	GPIOE
#define LCDMCU_FMC_D14_GPIO           	GPIOE
#define LCDMCU_FMC_D15_GPIO           	GPIOE
/*!< PIN >!*/
#define LCDMCU_FMC_D0_PIN            	ConfigIO_Pin0
#define LCDMCU_FMC_D1_PIN            	ConfigIO_Pin1
#define LCDMCU_FMC_D2_PIN            	ConfigIO_Pin8
#define LCDMCU_FMC_D3_PIN            	ConfigIO_Pin9
#define LCDMCU_FMC_D4_PIN            	ConfigIO_Pin10
#define LCDMCU_FMC_D5_PIN            	ConfigIO_Pin14
#define LCDMCU_FMC_D6_PIN            	ConfigIO_Pin15
#define LCDMCU_FMC_D7_PIN            	ConfigIO_Pin7
#define LCDMCU_FMC_D8_PIN            	ConfigIO_Pin8
#define LCDMCU_FMC_D9_PIN            	ConfigIO_Pin9
#define LCDMCU_FMC_D10_PIN            	ConfigIO_Pin10
#define LCDMCU_FMC_D11_PIN            	ConfigIO_Pin11
#define LCDMCU_FMC_D12_PIN            	ConfigIO_Pin12
#define LCDMCU_FMC_D13_PIN            	ConfigIO_Pin13
#define LCDMCU_FMC_D14_PIN            	ConfigIO_Pin14
#define LCDMCU_FMC_D15_PIN            	ConfigIO_Pin15
/*!< AFIO >!*/
#define LCDMCU_FMC_AF            		12



#define LCD_FMC_NEX         1             /* 使用FMC_NE1接LCD_CS,取值范围只能是: 1~4 */
#define LCD_FMC_AX          19            /* 使用FMC_A18接LCD_RS,取值范围是: 0 ~ 25 */

typedef struct
{
    volatile uint16_t LCD_REG;
    volatile uint16_t LCD_RAM;
} LCD_TypeDef;


#define LCD_FMC_BCRX        FMC_Bank1_R->BTCR[(LCD_FMC_NEX - 1) * 2]        /* BCR寄存器,根据LCD_FMC_NEX自动计算 */
#define LCD_FMC_BTRX        FMC_Bank1_R->BTCR[(LCD_FMC_NEX - 1) * 2 + 1]    /* BTR寄存器,根据LCD_FMC_NEX自动计算 */
#define LCD_FMC_BWTRX       FMC_Bank1E_R->BWTR[(LCD_FMC_NEX - 1) * 2]       /* BWTR寄存器,根据LCD_FMC_NEX自动计算 */
#define LCD_BASE        	(uint32_t)((0X60000000 + (0X4000000 * (LCD_FMC_NEX - 1))) | (((1 << LCD_FMC_AX) * 2) -2))
#define LCD             	((LCD_TypeDef *) LCD_BASE)



void lcdmcu_fmc_init(void);
void lcd_wr_data(volatile uint16_t data);       // 发数据
void lcd_wr_reg(volatile uint16_t regno);     // 发寄存器指令
uint16_t lcd_rd_data(void);						// LCD读数据






#endif






