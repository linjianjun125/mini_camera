#include "pic_decode.h"
#include "JPEG/tjpgd.h"
#include "BMP/bmp.h"

#include "ff.h"
#include "usart.h"
#include "malloc.h"
#include "lcdrgb.h"

/******************************************************************************************
 *
 *                                          显示JPEG图片函数
 *
 *****************************************************************************************/

size_t jpeg_inBuff_callback(JDEC *jd, uint8_t *buf, size_t num);
int jpeg_outBuffer_callback(JDEC *jd, void *rgbbuf, JRECT *rect);
uint16_t startX, startY;
uint8_t scale = 0;
lcdrgb_draw_dev_t* tdev;

uint8_t drawJPEG(lcdrgb_draw_dev_t *dev, char *filename)
{
    uint8_t res = 0, i;
    FIL *f_jpeg;
    JDEC *jpeg_dev;
    uint8_t *jpg_buffer;

    // 参数保存设置
    tdev = dev;

    // 分配内存
    f_jpeg = (FIL *)mymalloc(SRAMIN, sizeof(FIL));
    jpeg_dev = (JDEC *)mymalloc(SRAMIN, sizeof(JDEC));
    jpg_buffer = (uint8_t *)mymalloc(SRAMIN, JPEG_WBUF_SIZE);
    if (f_jpeg == NULL || jpeg_dev == NULL || jpg_buffer == NULL)
    {
        printf("draw_picture-申请内存失败\n");
        goto error;
    }

    // 打开文件
    res = f_open(f_jpeg, (const TCHAR *)filename, FA_READ);
    if (res != FR_OK)
    {
        f_close(f_jpeg);
        printf("draw_picture-打开图片文件失败\n");
        goto error;
    }

    // 解码准备
    res = jd_prepare(jpeg_dev, jpeg_inBuff_callback, jpg_buffer, JPEG_WBUF_SIZE, f_jpeg);
    if (res != JDR_OK)
    {
        f_close(f_jpeg);
        goto error;
    }
    // printf("draw_picture-图片原始的高度:%d\n", jpeg_dev->height);
    // printf("draw_picture-图片原始的宽度:%d\n", jpeg_dev->width);

    // 图片缩放
    for (i = 0; i < 3; i++)
    {
        if (dev->width >= (jpeg_dev->width >> scale) && dev->height >= (jpeg_dev->height >> scale))
        {
            // printf("draw_picture-图片缩放后的高度:%d\n", jpeg_dev->height >> scale);
            // printf("draw_picture-图片缩放后的宽度:%d\n", jpeg_dev->width >> scale);
            break;
        }
        scale++;
    }
    if (dev->width < jpeg_dev->width >> scale && dev->height < jpeg_dev->height >> scale)
    {
        f_close(f_jpeg);
        printf("draw_picture-图片太大了\n");
        goto error;
    }

    // 显示位置
    startX = (dev->width - (jpeg_dev->width >> scale)) / 2;
    startY = (dev->height - (jpeg_dev->height >> scale)) / 2;

    // 图片解码
    res = jd_decomp(jpeg_dev, jpeg_outBuffer_callback, scale);
    if (res != 0)
    {
        f_close(f_jpeg);
        printf("draw_picture-图片解码失败\n");
        goto error;
    }

    myfree(SRAMIN, f_jpeg);
    myfree(SRAMIN, jpeg_dev);
    myfree(SRAMIN, jpg_buffer);
    f_close(f_jpeg);
    return Return_uOK;

error:
    myfree(SRAMIN, f_jpeg);
    myfree(SRAMIN, jpeg_dev);
    myfree(SRAMIN, jpg_buffer);
    return Return_uERR;
}

/**
 * @brief  图片输出回调函数
 * @param  jd: 储存待解码的对象信息的结构体
 * @param  buf: 输入数据缓冲区
 * @param  num: 需要从输入数据流读出的字节数
 * @retval 读取到的字节数
 */
size_t jpeg_inBuff_callback(JDEC *jd, uint8_t *buf, size_t num)
{
    uint16_t rb;
    FIL *dev = (FIL *)jd->device; // 图片信息

    if (buf)
    {
        f_read(dev, buf, num, (UINT *)&rb);
        return rb;
    }
    else
    {
        return (f_lseek(dev, f_tell(dev) + num) == FR_OK) ? num : 0;
    }
}

/**
 * @brief   图片输出回调函数
 * @param   jd: 储存待解码的对象信息的结构体
 * @param   rgbbuf: 指向等待输出的RGB位图数据的指针
 * @param   rect: 等待输出的矩形图像的参数
 * @retval  返回值
 */
int jpeg_outBuffer_callback(JDEC *jd, void *rgbbuf, JRECT *rect)
{
    // uint16_t i, j;
    // uint32_t now = 0;
    // uint32_t temp;
    // uint16_t *tempBuf;
    // uint8_t* buff;

    // tempBuf = (uint16_t *)rgbbuf;
    // buff = (uint8_t*)tdev->buff;

    // for (i = rect->top; i <= rect->bottom; i++)
    // {
    //     for (j = rect->left; j <= rect->right; j++)
    //     {
    //         if (j < tdev->showLeft || j > tdev->showRight || i < tdev->showTop || i > tdev->showBottom)
    //             break;
    //         temp = (startY + i) * tdev->width + startX + j;
    //         buff[temp * 2]      = (uint8_t)(tempBuf[now] >> 8);
    //         buff[temp * 2 + 1]  = (uint8_t)(tempBuf[now]);
    //         //buff[temp] = tempBuf[now];
    //         now++;
    //     }
    // }
    printf("ss");
    tdev->colorFill(startX + rect->left, startY + rect->top, startX + rect->right, startY + rect->bottom, (lcdrgb_color_t*)rgbbuf);

    return 0;
}

















/******************************************************************************************
 *
 *                                          显示黑白图片函数
 *
 *****************************************************************************************/
void drawBitmap(lcdrgb_draw_dev_t *dev, int x, int y, uint8_t *icon, uint16_t width, uint16_t height)
{
    uint16_t i, j, k;
    uint8_t temp;
    int x0 = x;

    if (x + width < 0 || y + height < 0)
        return;

    for (j = 0; j < height / 8; j++)
    {
        x = x0;
        for (i = 0; i < width; i++)
        {
            temp = *icon;
            for (k = 0; k < 8; k++)
            {
                if (x >= dev->showLeft && x <= dev->showRight && y >= dev->showTop && y <= dev->showBottom)
                {
                    if (temp & 0x01)
                        dev->drawPoint(x, y, dev->fontColor);
                    else
                        dev->drawPoint(x, y, dev->bgColor);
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


































uint16_t color_blendRGB565(uint16_t bgcolor, uint16_t setcolor, uint8_t alpha)
{
    uint32_t src2;
    uint32_t dst2;

    src2 = ((bgcolor << 16) | bgcolor) & 0x07E0F81F;
    dst2 = ((setcolor << 16) | setcolor) & 0x07E0F81F;
	
    dst2 = ((((dst2 - src2) * alpha) >> 5) + src2) & 0x07E0F81F;
	
    return (dst2 >> 16) | dst2;
}






uint8_t drawBMP(lcdrgb_draw_dev_t *dev, char *fileName)
{
    FIL *ftemp;
    uint8_t res;
    uint32_t br;
    uint32_t i, j;
    uint8_t *fbuff, *tbuff;
    RGBQUAD *cbuff;
    BITMAP_FILE_HEADER FileHeader;
    BITMAP_INFO_HEADER InfoHeader;

    int h, w, Width, pixBite;
    int posX, posY;
    uint32_t r, g, b, a, color, acolor;

    // 申请内存
    ftemp = (FIL *)mymalloc(SRAMIN, sizeof(FIL));
    if (ftemp == NULL)
    {
        printf("picture:申请内存失败\n");
        goto error;
    }

    // 获取文件信息
    f_open(ftemp, fileName, FA_READ);
    res = f_read(ftemp, &FileHeader, sizeof(BITMAP_FILE_HEADER), &br);
    res = f_read(ftemp, &InfoHeader, sizeof(BITMAP_INFO_HEADER), &br);
    if (res != FR_OK)
    {
        printf("读取失败\n");
        goto error;
    }
    // printf("文件大小%d\n", FileHeader.bfSize);
    // printf("数据区偏移量%d\n", FileHeader.bfOffBits);
    // printf("图像的宽度%d\n", InfoHeader.biWidth);
    // printf("图像的高度%d\n", InfoHeader.biHeight);
    // printf("图像的像素位数%d\n", InfoHeader.biBitCount);

    if(InfoHeader.biBitCount < BMP_BIT16)
    {
        cbuff = (RGBQUAD *)mymalloc(SRAMIN, FileHeader.bfOffBits - 54);
        res = f_read(ftemp, cbuff, FileHeader.bfOffBits - 54, &br);
        if (cbuff == NULL)
        {
            printf("picture:申请内存失败\n");
            goto error;
        }
    }

    posX = (dev->width - InfoHeader.biWidth)/2;
    posY = (dev->height - InfoHeader.biHeight)/2;

    h = 0, w = 0;
    pixBite = InfoHeader.biBitCount / 8;
    Width = (((InfoHeader.biWidth * InfoHeader.biBitCount + 31) >> 5) << 2);
    fbuff = (uint8_t *)mymalloc(SRAMIN, Width * 10);
    if (fbuff == NULL)
    {
        printf("picture:申请内存失败\n");
        goto error;
    }


    for (i = 0; i < InfoHeader.biHeight / 10 + 1; i++)
    {
        res = f_read(ftemp, fbuff, Width * 10, &br);
        if (res != FR_OK)
        {
            goto error;
        }
        tbuff = fbuff;

        for (j = 0; j < InfoHeader.biWidth * 10; j++)
        {
            if(InfoHeader.biBitCount == BMP_BIT32)
            {
                b = (*tbuff);tbuff++;
                g = (*tbuff);tbuff++;
                r = (*tbuff);tbuff++;
                a = (*tbuff);tbuff++;
                color = (((r >> 3) & (0x1F)) << 11 | ((g >> 2) & (0x3F)) << 5 | (b >> 3) & (0x1F));
                acolor = color_blendRGB565(dev->bgColor, color, a/8);
                dev->drawPoint(posX + w, posY + InfoHeader.biHeight - h, acolor);
            }
            else if(InfoHeader.biBitCount == BMP_BIT24)
            {
                b = (*tbuff);tbuff++;
                g = (*tbuff);tbuff++;
                r = (*tbuff);tbuff++;
                color = (((r >> 3) & (0x1F)) << 11 | ((g >> 2) & (0x3F)) << 5 | (b >> 3) & (0x1F));
                dev->drawPoint(posX + w, posY + InfoHeader.biHeight - h, color);
            }
            else if (InfoHeader.biBitCount == BMP_BIT8)
            {
                b = cbuff[*tbuff].rgbBlue;
                g = cbuff[*tbuff].rgbGreen;
                r = cbuff[*tbuff].rgbRed;
                tbuff++;
                color = (((r >> 3) & (0x1F)) << 11 | ((g >> 2) & (0x3F)) << 5 | (b >> 3) & (0x1F));
                dev->drawPoint(posX + w, posY + InfoHeader.biHeight - h, color);
            }
            else
            {
                printf("该颜色深度不支持解码\n");
                goto error;
            }

            if (w > InfoHeader.biWidth - 1)
            {
                tbuff += (Width - InfoHeader.biWidth * pixBite);
                w = 0;
                h++;

                if (h > InfoHeader.biHeight - 1)
                   goto ok;
            }
            w++;
        }
    }

ok:
    myfree(SRAMIN, cbuff);
    myfree(SRAMIN, fbuff);

    f_close(ftemp);
    myfree(SRAMIN, ftemp);

    return Return_uOK;


error:
    myfree(SRAMIN, cbuff);
    myfree(SRAMIN, fbuff);

    f_close(ftemp);
    myfree(SRAMIN, ftemp);
    return Return_uERR;
}


uint8_t drawAreaBMP(lcdrgb_draw_dev_t *dev, char *fileName, int x, int y, uint16_t bgcolor)
{
    FIL *ftemp;
    uint8_t res;
    uint32_t br;
    uint32_t i, j;
    uint8_t *fbuff, *tbuff;
    RGBQUAD *cbuff;
    BITMAP_FILE_HEADER FileHeader;
    BITMAP_INFO_HEADER InfoHeader;

    int h, w, Width, pixBite;
    uint32_t r, g, b, a, color, acolor;

    // 申请内存
    ftemp = (FIL *)mymalloc(SRAMIN, sizeof(FIL));
    if (ftemp == NULL)
    {
        printf("picture:申请内存失败\n");
        goto error;
    }

    // 获取文件信息
    f_open(ftemp, fileName, FA_READ);
    res = f_read(ftemp, &FileHeader, sizeof(BITMAP_FILE_HEADER), &br);
    res = f_read(ftemp, &InfoHeader, sizeof(BITMAP_INFO_HEADER), &br);
    if (res != FR_OK)
    {
        printf("读取失败\n");
        goto error;
    }
	
    if(FileHeader.bfOffBits < BMP_BIT16)
    {
        cbuff = (RGBQUAD *)mymalloc(SRAMIN, FileHeader.bfOffBits - 54);
        res = f_read(ftemp, cbuff, FileHeader.bfOffBits - 54, &br);
        if (cbuff == NULL)
        {
            printf("picture:申请内存失败\n");
            goto error;
        }
    }

    h = 0, w = 0;
    pixBite = InfoHeader.biBitCount / 8;
    Width = (((InfoHeader.biWidth * InfoHeader.biBitCount + 31) >> 5) << 2);
    fbuff = (uint8_t *)mymalloc(SRAMIN, Width * 10);
    if (fbuff == NULL)
    {
        printf("picture:申请内存失败\n");
        goto error;
    }


    for (i = 0; i < InfoHeader.biHeight / 10 + 1; i++)
    {
        res = f_read(ftemp, fbuff, Width * 10, &br);
        if (res != FR_OK)
        {
            goto error;
        }
            
        tbuff = fbuff;

        for (j = 0; j < InfoHeader.biWidth * 10; j++)
        {
            if(InfoHeader.biBitCount == BMP_BIT32)
            {
                b = (*tbuff);tbuff++;
                g = (*tbuff);tbuff++;
                r = (*tbuff);tbuff++;
                a = (*tbuff);tbuff++;
                color = (((r >> 3) & (0x1F)) << 11 | ((g >> 2) & (0x3F)) << 5 | (b >> 3) & (0x1F));
                acolor = color_blendRGB565(bgcolor, color, a/8);
                
                dev->drawPoint(x + w, y + InfoHeader.biHeight - h, acolor);
            }
            else if(InfoHeader.biBitCount == BMP_BIT24)
            {
                b = (*tbuff);tbuff++;
                g = (*tbuff);tbuff++;
                r = (*tbuff);tbuff++;
                color = (((r >> 3) & (0x1F)) << 11 | ((g >> 2) & (0x3F)) << 5 | (b >> 3) & (0x1F));
                dev->drawPoint(x + w, y + InfoHeader.biHeight - h, color);
            }
            else if (InfoHeader.biBitCount == BMP_BIT8)
            {
                b = cbuff[*tbuff].rgbBlue;
                g = cbuff[*tbuff].rgbGreen;
                r = cbuff[*tbuff].rgbRed;
                tbuff++;
                color = (((r >> 3) & (0x1F)) << 11 | ((g >> 2) & (0x3F)) << 5 | (b >> 3) & (0x1F));
                dev->drawPoint(x + w, y + InfoHeader.biHeight - h, color);
            }
            else
            {
                printf("该颜色深度不支持解码\n");
            }

            

            if (w > InfoHeader.biWidth - 1)
            {
                tbuff += (Width - InfoHeader.biWidth * pixBite);
                w = 0;
                h++;

                if (h > InfoHeader.biHeight - 1)
                    goto ok;
            }
            w++;
        }
    }

ok:
    myfree(SRAMIN, cbuff);
    myfree(SRAMIN, fbuff);

    f_close(ftemp);
    myfree(SRAMIN, ftemp);

    return Return_uOK;


error:
    myfree(SRAMIN, cbuff);
    myfree(SRAMIN, fbuff);

    f_close(ftemp);
    myfree(SRAMIN, ftemp);
    return Return_uERR;
}


