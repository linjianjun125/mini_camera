#include "ui_draw_graph.h"
#include "../../../system/debug.h"
#include "../../../system/sys.h"
#include "../../../devices/lcdmcu/lcdmcu.h"

/*
 * @brief  画点
 * @param  dev：绘画结构体
 * @param  x, y：坐标
 * @return 无
 */
void ui_draw_point(ui_draw_dev_t *dev, int x, int y)
{
    if (x >= dev->area.x1 && x <= dev->area.x2 && y >= dev->area.y1 && y <= dev->area.y2)
	{
        dev->ui_draw_point(x, y, dev->color);
	}
}

/*
 * @brief  画颜色点
 * @param  dev：绘画结构体
 * @param  x, y：坐标
 * @param  color：颜色
 * @return 无
 */
void ui_draw_color_point(ui_draw_dev_t *dev, int x, int y, ui_color_t color)
{
    if (x >= dev->area.x1 && x <= dev->area.x2 && y >= dev->area.y1 && y <= dev->area.y2)
	{
        dev->ui_draw_point(x, y, color);
	}
}


/*
 * @brief  画横线
 * @param  dev：绘画结构体
 * @param  x, y：起始坐标
 * @param  w：长度
 * @return 无
 */
void ui_draw_hline(ui_draw_dev_t *dev, int x, int y, int w)
{
    int end = x + w;
    int a;
    for (a = x; a < end; a++)
    {
        ui_draw_point(dev, a, y); 
    }
}

/*
 * @brief  画竖线
 * @param  dev：绘画结构体
 * @param  x, y：起始坐标
 * @param  h：长度
 * @return 无
 */
void ui_draw_vline(ui_draw_dev_t *dev, int x, int y, int h)
{
    int end = y + h;
    int a;
    for (a = y; a < end; a++)
    {
        ui_draw_point(dev, x, a); // 画点
    }
}

/*
 * @brief  画直线
 * @param  dev：绘画结构体
 * @param  x1, y1：起始坐标
 * @param  x2, y2：结束坐标
 * @return 无
 */
void ui_draw_line(ui_draw_dev_t *dev, int x1, int y1, int x2, int y2)
{
    unsigned short us;
    unsigned short usX_Current, usY_Current;

    int lError_X = 0, lError_Y = 0, lDelta_X, lDelta_Y, lDistance;
    int lIncrease_X, lIncrease_Y;

    lDelta_X = x2 - x1; // 计算坐标增量
    lDelta_Y = y2 - y1;

    usX_Current = x1;
    usY_Current = y1;

    if (lDelta_X > 0)
        lIncrease_X = 1; // 设置单步方向

    else if (lDelta_X == 0)
        lIncrease_X = 0; // 垂直线

    else
    {
        lIncrease_X = -1;
        lDelta_X = -lDelta_X;
    }

    if (lDelta_Y > 0)
        lIncrease_Y = 1;

    else if (lDelta_Y == 0)
        lIncrease_Y = 0; // 水平线
    else
    {
        lIncrease_Y = -1;
        lDelta_Y = -lDelta_Y;
    }

    if (lDelta_X > lDelta_Y)
        lDistance = lDelta_X; // 选取基本增量坐标轴
    else
        lDistance = lDelta_Y;

    for (us = 0; us <= lDistance + 1; us++) // 画线输出
    {
       
        ui_draw_point(dev, usX_Current, usY_Current);

        lError_X += lDelta_X;
        lError_Y += lDelta_Y;

        if (lError_X > lDistance)
        {
            lError_X -= lDistance;
            usX_Current += lIncrease_X;
        }

        if (lError_Y > lDistance)
        {
            lError_Y -= lDistance;
            usY_Current += lIncrease_Y;
        }
    }
}




/*
 * @brief  画矩形
 * @param  dev：绘画结构体
 * @param  left, top：左上坐标
 * @param  right, bottom：右下坐标
 * @return 无
 */
void ui_draw_rect(ui_draw_dev_t *dev, int left, int top, int right, int bottom)
{
    ui_draw_line(dev, left, top, right, top);
    ui_draw_line(dev, left, bottom, right, bottom);
    ui_draw_line(dev, left, top, left, bottom);
    ui_draw_line(dev, right, top, right, bottom);
}

/*
 * @brief  画填充矩形
 * @param  dev：绘画结构体
 * @param  left, top：左上坐标
 * @param  right, bottom：右下坐标
 * @return 无
 */
void ui_draw_fill_rect(ui_draw_dev_t *dev, int left, int top, int right, int bottom)
{
    if (left > dev->area.x2 || right < dev->area.x1 || top > dev->area.y2 || bottom < dev->area.y1)
        return;

    int Left = MAX(dev->area.x1, left);
    int Right = MIN(dev->area.x2, right);
    int Top = MAX(dev->area.y1, top);
    int Bottom = MIN(dev->area.y2, bottom);
	
	dev->fill_color(Left, Top, Right, Bottom, dev->color);

}



