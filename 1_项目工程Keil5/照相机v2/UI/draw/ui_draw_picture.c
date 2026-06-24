#include "ui_draw_picture.h"
#include "../../../system/debug.h"
#include "../../../middle/pic_decode/JPEG/tjpgd.h"
#include "../../../middle/pic_decode/BMP/bmp.h"
#include "../../../middle/fatfs/ff.h"
#include "../../../middle/malloc/malloc.h"


 /******************************************************************************************
 *                                       显示黑白图片函数
 *****************************************************************************************/
void drawBitmap(ui_draw_dev_t *dev, int x, int y, uint8_t *icon, uint16_t width, uint16_t height)
{
    uint16_t i, j, k;
    uint8_t temp;
    int x0 = x;

    if (x + width < dev->area.x1 || x > dev->area.x2 || y + height < dev->area.y1 || y > dev->area.y2) return;

    for (j = 0; j < height / 8; j++)
    {
        x = x0;
        for (i = 0; i < width; i++)
        {
            temp = *icon;
            for (k = 0; k < 8; k++)
            {
				if (temp & 0x01){
					ui_draw_color_point(dev, x, y, dev->color);
				}
                temp >>= 1;
                y++;
            }
            y -= 8;
            x++;
            icon++;
        }
        y += 8;
    }
}



void ui_draw_bitmap_area_algin(ui_draw_dev_t *dev, uint8_t *icon, uint16_t width, uint16_t height,
				ui_area_t *algin_area, ui_area_align_t aliggn, int offx, int offy)
{
	ui_area_t area;
	area.x1 = 0, area.x2 = width -1;
	area.y1 = 0, area.y2 = height -1;
	
	area_align(algin_area, &area, aliggn, offx, offy);
	drawBitmap(dev, area.x1, area.y1, icon, width, height);
}









/******************************************************************************************
 *                                    显示BMP图片函数
 *****************************************************************************************/
static int bmp_px, bmp_py;
static ui_draw_dev_t *bmp_draw_dev;
static void bmp_decode_callback(int x, int y, uint16_t color, uint8_t a)
{
	if(a!=0){
		uint16_t acolor = color_blendRGB565(bmp_draw_dev->color, color, a/8);
		bmp_draw_dev->ui_draw_point(bmp_px + x, bmp_py + y, acolor);
	}
	else
	{
		bmp_draw_dev->ui_draw_point(bmp_px + x, bmp_py + y, color);
	
	}
}


uint8_t ui_draw_bmp_area_algin(ui_draw_dev_t *dev, char *filename,
			ui_area_t *algin_area, ui_area_align_t aliggn, int offx, int offy)
{
	uint8_t res = 0;
    bmp_decode_dev_t bmp_decode_dev;
	ui_area_t area;
	int dst_w, dst_h;
	bmp_draw_dev = dev;

    // 解码准备
    res = bmp_decode_prepare(&bmp_decode_dev, filename, bmp_decode_callback);
    if (res != Return_uOK){
		printf("[error] ui_draw_bmp_area_algin 解码准备失败\n");
        return  Return_uERR;
    }

	
	// 图片缩放
	int width = dev->area.x2 - dev->area.x1 + 1;
	int height = dev->area.y2 - dev->area.y1 + 1;
	bool isscale;
	if(width < bmp_decode_dev.ImgWidth || height < bmp_decode_dev.ImgHeight)
	{
		isscale = true;
		float scale1 = (float)width/bmp_decode_dev.ImgWidth;
		float scale2 = (float)height/bmp_decode_dev.ImgHeight;
		float scale = scale1<scale2?scale1:scale2;
		dst_w = bmp_decode_dev.ImgWidth * scale -1;
		dst_h = bmp_decode_dev.ImgHeight * scale -1; 
		
	}
	else
	{
		isscale = false;
		dst_w = bmp_decode_dev.ImgWidth;
		dst_h = bmp_decode_dev.ImgHeight; 	
	}
	
	// 显示区域设置
	area.x1 = 0, area.x2 = dst_w;
	area.y1 = 0, area.y2 = dst_h;
	area_align(algin_area, &area, aliggn, offx, offy);
	bmp_px = area.x1, bmp_py = area.y1;
	
	
	// 图片解码
	if(isscale==false){
		res = bmp_decode(&bmp_decode_dev);
	}
	else{
		res = bmp_decode_scale(&bmp_decode_dev, dst_w, dst_h);
	}
    if (res != Return_uOK)
    {
        printf("[error] ui_draw_bmp_area_algin 图片解码失败\n");
		return  Return_uERR;
    }

	return  Return_uOK;
}






/******************************************************************************************
 *                                          显示JPEG图片函数
 *****************************************************************************************/
static int sx, sy;
static ui_draw_dev_t* tdev;
static size_t jpeg_inBuff_callback(JDEC *jd, uint8_t *buf, size_t num)
{
    uint16_t rb;
    FIL *dev = (FIL *)jd->device; 
    if (buf){
        f_read(dev, buf, num, (UINT *)&rb);
        return rb;
    }
    else{
        return (f_lseek(dev, f_tell(dev) + num) == FR_OK) ? num : 0;
    }
}

static int jpeg_outBuffer_callback(JDEC *jd, void *rgbbuf, JRECT *rect)
{
	tdev->fill_colors(sx + rect->left, sy + rect->top, sx + rect->right, sy + rect->bottom, (ui_color_t*)rgbbuf);
    return 0;
}


uint8_t ui_draw_jpeg_area_algin(ui_draw_dev_t *dev, char *f_name, 
	ui_area_t *algin_area, ui_area_align_t aliggn, int offx, int offy)
{
    uint8_t res = 0, ret;
    tdev = dev;
	int width, height, scale_w, scale_h, scale;
	ui_area_t area;

    // 分配内存
    FIL *f_jpeg = (FIL *)mymalloc(sizeof(FIL));
    JDEC *jpeg_dev = (JDEC *)mymalloc(sizeof(JDEC));
    uint8_t *jpg_buffer = (uint8_t *)mymalloc(JPEG_WBUF_SIZE);
    if (f_jpeg == NULL || jpeg_dev == NULL || jpg_buffer == NULL){
        printf("[error] ui_draw_jpeg_area_algin 申请内存失败\n");
		ret = Return_uERR;
        goto finish;
    }

    // 打开文件
    res = f_open(f_jpeg, (const TCHAR *)f_name, FA_READ);
    if (res != FR_OK){
        printf("[error] ui_draw_jpeg_area_algin 打开图片文件失败\n");
		ret = Return_uERR;
        goto finish;
    }

    // 解码准备
    res = jd_prepare(jpeg_dev, jpeg_inBuff_callback, jpg_buffer, JPEG_WBUF_SIZE, f_jpeg);
    if (res != JDR_OK){
        ret = Return_uERR;
        goto finish;
    }
    

	// 图片缩放
	width = dev->area.x2 - dev->area.x1;
	height = dev->area.y2 - dev->area.y1;
    for (scale = 0; scale < 3; scale++)
    {
		scale_w = jpeg_dev->width >> scale;
		scale_h = jpeg_dev->height >> scale;
        if(width >= scale_w && height >= scale_h){
            break;
        }
    }
	
	// 显示区域设置
	area.x1 = 0, area.x2 = scale_w;
	area.y1 = 0, area.y2 = scale_h;
	area_align(algin_area, &area, aliggn, offx, offy);
	sx = area.x1, sy = area.y1;

    // 图片解码
    res = jd_decomp(jpeg_dev, jpeg_outBuffer_callback, scale);
    if (res != 0)
    {
        printf("[error] ui_draw_jpeg_area_algin 图片解码失败\n");
        ret = Return_uERR;
        goto finish;
    }

	
	ret = Return_uOK;

finish:
	f_close(f_jpeg);
    myfree( f_jpeg);
    myfree(jpeg_dev);
    myfree(jpg_buffer);
    return ret;
}












