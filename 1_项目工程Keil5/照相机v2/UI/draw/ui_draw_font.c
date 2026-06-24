#include "ui_draw_font.h"
#include "../../system/debug.h"
#include "../../middle/fonts/fonts.h"
#include "../../middle/fonts/font_ascll.h"
#include "../../middle/malloc/malloc.h"




/*
 * @brief  画字符
 * @param  dev：绘画结构体
 * @param  x, y：起始坐标
 * @param  chr：字符
 * @param  size：大小
 * @return 无
 */
void ui_draw_char(ui_draw_dev_t *dev, int x, int y, char chr, fontSize_t size)
{
	int y0 = y;
    uint8_t temp, t, k;
    uint8_t *fontBuff;
    uint8_t fontBuffSize;
    char ch;

    if (x + size / 2 < dev->area.x1 || x > dev->area.x2 || y + size < dev->area.y1 || y > dev->area.y2)
        return;

    fontBuffSize = (size / 8 + ((size % 8) ? 1 : 0)) * (size / 2);
    ch = chr - ' ';
    if (size == Font_Size12)
        fontBuff = (uint8_t *)font_ascll_1206[ch];
    else if (size == Font_Size16)
        fontBuff = (uint8_t *)font_ascll_1608[ch];
    else if (size == Font_Size24)
        fontBuff = (uint8_t *)font_ascll_2412[ch];
    else if (size == Font_Size32)
        fontBuff = (uint8_t *)font_ascll_3216[ch];
    else
    {
        printf("[error] ui_draw_char字体大小错误\n");
        return;
    }

    for (t = 0; t < fontBuffSize; t++)
    {
        temp = fontBuff[t];

        for (k = 0; k < 8; k++)
        {
			if (temp & 0x80){
				ui_draw_color_point(dev, x, y, dev->color);
			}

            temp <<= 1;
            y++;

            if ((y - y0) == size)
            {
                y = y0;
                x++;
                break;
            }
        }
    }
}


/*
 * @brief  画汉字
 * @param  dev：绘画结构体
 * @param  x, y：起始坐标
 * @param  pcFont：汉字
 * @param  size：大小
 * @return 无
 */
void ui_draw_font(ui_draw_dev_t *dev, int x, int y, char *pcFont, fontSize_t size)
{
    int y0 = y;
    uint8_t fontBuffSize;
    uint8_t temp, t, k;
    uint8_t *font, *fontBuff;

    if (x + size < dev->area.x1 || x > dev->area.x2 || y + size < dev->area.y1 || y > dev->area.y2) return;

    font = (uint8_t*)pcFont;
    fontBuffSize = (size / 8 + ((size % 8) ? 1 : 0)) * (size);
    fontBuff = mymalloc(fontBuffSize);
    if (fontBuff == NULL)
    {
        printf("[error] ui_draw_font分配内存失败\n");
        return;
    }

    font_getFontData(font, fontBuff, size);
    
    for (t = 0; t < fontBuffSize; t++)
    {
        temp = fontBuff[t];

        for (k = 0; k < 8; k++)
        {
			if (temp & 0x80){
				ui_draw_color_point(dev, x, y, dev->color);
			}	

            temp <<= 1;
            y++;

            if (y - y0 == size)
            {
                y = y0;
                x++;
                break;
            }
        }
    }

    myfree(fontBuff);
}

/*
 * @brief  画字符串(字符和汉字)
 * @param  dev：绘画结构体
 * @param  x, y：起始坐标
 * @param  str：字符串
 * @param  size：大小
 * @return 无
 */
void ui_draw_text(ui_draw_dev_t *dev, int x, int y, char *str, fontSize_t size)
{
    int posX, posY;
    uint8_t *pstr = (uint8_t*)str;

    posX = x;
    posY = y;

    while (*pstr != 0)
    {
        if (*pstr < 0x80)
        {
            if(*pstr != '\n')
            {
                ui_draw_char(dev, posX, posY, *pstr, size);
                posX += size / 2;
            }
            else
            {
                posX = x;
                posY += size; 
            }
            pstr++;
        }
        else
        {
            ui_draw_font(dev, posX, posY, (char*)pstr, size);
            pstr += 2;
            posX += size;
        }
    }
}


static void get_font_area(char* str, fontSize_t size, ui_area_t *area)
{
    char *pstr = str;
	
	area->x1 = 0, area->x2 = 0, area->y1 = 0, area->y2 = size;
	int posx = 0;

    while (*pstr != 0)
    {
        if (*pstr < 0x80)
        {
            if(*pstr != '\n')
			{
                posx += size / 2;
            }
            else
			{
				if(posx > area->x2){
					area->x2 = posx;
				}
				posx = 0;
                area->y2 += size; 
            }
            pstr++;
        }
        else
        {
            posx += size;
			pstr += 2;
        }
    }
	
	if(posx > area->x2){
		area->x2 = posx;
	}
}


/*
 * @brief  在某一区域画字符串(字符和汉字)
 * @param  dev：绘画结构体
 * @param  x, y：起始坐标
 * @param  str：字符串
 * @param  size：大小
 * @return 无
 */
void ui_draw_text_area_align(ui_draw_dev_t *dev, char *str, fontSize_t size,
						ui_area_t *show_area,  ui_area_align_t aliggn, int offx, int offy)
{
	ui_area_t area;
	get_font_area(str, size, &area);
	
	area_align(show_area, &area, aliggn, offx, offy);

	ui_draw_text(dev, area.x1, area.y1, str, size);
}





























