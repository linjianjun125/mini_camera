#include "lcdmcu_fmc.h"
#include "lcdmcu.h"
#include "../../system/delay.h"


void lcd_ex_st7789_reginit(void)
{
    lcd_wr_reg(0x11);

    sys_delay_ms(120); 

    lcd_wr_reg(0x36);
    lcd_wr_data(0x00);


    lcd_wr_reg(0x3A);
    lcd_wr_data(0X05);

    lcd_wr_reg(0xB2);
    lcd_wr_data(0x0C);
    lcd_wr_data(0x0C);
    lcd_wr_data(0x00);
    lcd_wr_data(0x33);
    lcd_wr_data(0x33);

    lcd_wr_reg(0xB7);
    lcd_wr_data(0x35);

    lcd_wr_reg(0xBB); /* vcom */
    lcd_wr_data(0x32);  /* 30 */

    lcd_wr_reg(0xC0);
    lcd_wr_data(0x0C);

    lcd_wr_reg(0xC2);
    lcd_wr_data(0x01);

    lcd_wr_reg(0xC3); /* vrh */
    lcd_wr_data(0x10);  /* 17 0D */

    lcd_wr_reg(0xC4); /* vdv */
    lcd_wr_data(0x20);  /* 20 */

    lcd_wr_reg(0xC6);
    lcd_wr_data(0x0f);

    lcd_wr_reg(0xD0);
    lcd_wr_data(0xA4); 
    lcd_wr_data(0xA1); 

    lcd_wr_reg(0xE0); /* Set Gamma  */
    lcd_wr_data(0xd0);
    lcd_wr_data(0x00);
    lcd_wr_data(0x02);
    lcd_wr_data(0x07);
    lcd_wr_data(0x0a);
    lcd_wr_data(0x28);
    lcd_wr_data(0x32);
    lcd_wr_data(0X44);
    lcd_wr_data(0x42);
    lcd_wr_data(0x06);
    lcd_wr_data(0x0e);
    lcd_wr_data(0x12);
    lcd_wr_data(0x14);
    lcd_wr_data(0x17);


    lcd_wr_reg(0XE1);  /* Set Gamma */
    lcd_wr_data(0xd0);
    lcd_wr_data(0x00);
    lcd_wr_data(0x02);
    lcd_wr_data(0x07);
    lcd_wr_data(0x0a);
    lcd_wr_data(0x28);
    lcd_wr_data(0x31);
    lcd_wr_data(0x54);
    lcd_wr_data(0x47);
    lcd_wr_data(0x0e);
    lcd_wr_data(0x1c);
    lcd_wr_data(0x17);
    lcd_wr_data(0x1b); 
    lcd_wr_data(0x1e);


    lcd_wr_reg(0x2A);
    lcd_wr_data(0x00);
    lcd_wr_data(0x00);
    lcd_wr_data(0x00);
    lcd_wr_data(0xef);

    lcd_wr_reg(0x2B);
    lcd_wr_data(0x00);
    lcd_wr_data(0x00);
    lcd_wr_data(0x01);
    lcd_wr_data(0x3f);

    lcd_wr_reg(0x29); /* display on */
}
