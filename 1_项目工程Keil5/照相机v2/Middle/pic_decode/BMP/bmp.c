#include "bmp.h"

#include "../../system/debug.h"
#include "../../middle/fatfs/ff.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/fatfs/ff.h"
#include "../../devices/dma2d/dma2d.h"


// 计算每行的字节数（考虑4字节对齐）
int calculateRowBtye(int width, int pixBit) {
    return ((width * pixBit + 31) / 32) * 4;
}

uint8_t bmp_decode_prepare(bmp_decode_dev_t* dev, char* fname,
			void (*decode_callback)(int x, int y, uint16_t rgb, uint8_t a))
{
    uint8_t res, ret;
	uint32_t br;
	dev->decode_callback = decode_callback;

	
	// 分配内存 打开文件
	dev->fs = (FIL *)mymalloc( sizeof(FIL));
    if (dev->fs == NULL)
	{
		ret = Return_uERR;
        goto finish;
    }
    res = f_open(dev->fs, (const TCHAR *)fname, FA_READ);
    if (res != FR_OK){
		ret = Return_uERR;
        goto finish;
    }
	
	// 读取文件
    res = f_read((FIL *)dev->fs, &dev->FileHeader, sizeof(BITMAP_FILE_HEADER), &br);
	res = f_read((FIL *)dev->fs, &dev->InfoHeader, sizeof(BITMAP_INFO_HEADER), &br);
    if (res != FR_OK){
		ret = Return_uERR;
        goto finish;
    }
	
	if(!(dev->InfoHeader.biBitCount == BMP_BIT32 || dev->InfoHeader.biBitCount == BMP_BIT24 || 
	   dev->InfoHeader.biBitCount == BMP_BIT16 || dev->InfoHeader.biBitCount == BMP_BIT8))
	{
		ret = Return_uERR;
        goto finish;
	}
	
	// 调色板
    if(dev->InfoHeader.biBitCount == BMP_BIT8)
    {
        dev->pallet = (RGBQUAD *)mymalloc( dev->FileHeader.bfOffBits - 54);
		if (dev->pallet == NULL){
            ret = Return_uERR;
            goto finish;
        }
        res = f_read((FIL *)dev->fs, dev->pallet, dev->FileHeader.bfOffBits - 54, &br);
    }

    dev->ImgWidth = dev->InfoHeader.biWidth;
    dev->ImgHeight = dev->InfoHeader.biHeight;
    return Return_uOK;
	
finish:
	f_close(dev->fs);
	myfree( dev->fs);
	return ret;
}


uint8_t bmp_decode(bmp_decode_dev_t *dev)
{
    int ret, res, w = 0, h = 0;
    uint8_t* buf, *tbuff;
    uint32_t rgb, r, g, b, a, br;


    int Width = calculateRowBtye(dev->InfoHeader.biWidth, dev->InfoHeader.biBitCount);	//计算一行的字节数
    buf = (uint8_t *)mymalloc( Width);											//申请一行的内存
    if (buf == NULL){
        printf("[error] bmp_decode 申请内存失败\n");
        ret = Return_uERR;
        goto finish;
    }


	f_lseek((FIL *)dev->fs, dev->FileHeader.bfOffBits);
    for (h = dev->InfoHeader.biHeight-1; h >= 0; h--)
    {
        res = f_read((FIL *)dev->fs, buf, Width, &br);
        if (res != FR_OK){
		printf("[error] bmp_decode 读取图片失败\n");
            ret = Return_uERR;
            goto finish;
        }
        tbuff = buf;

        for (w = 0; w < dev->InfoHeader.biWidth; w++)
        {
            if(dev->InfoHeader.biBitCount == BMP_BIT32)
            {
                b = (*tbuff);tbuff++;
                g = (*tbuff);tbuff++;
                r = (*tbuff);tbuff++;
                a = (*tbuff);tbuff++;
				rgb = ((r >> 3) << 11 | (g >> 2) << 5 | (b >> 3));
				dev->decode_callback(w, h, rgb, a);
            }
            else if(dev->InfoHeader.biBitCount == BMP_BIT24)
            {
                b = (*tbuff);tbuff++;
                g = (*tbuff);tbuff++;
                r = (*tbuff);tbuff++;
				rgb = ((r >> 3) << 11 | (g >> 2) << 5 | (b >> 3));
                dev->decode_callback(w, h, rgb, 0);
            }
            else if(dev->InfoHeader.biBitCount == BMP_BIT16)
            {
				rgb = *((uint16_t*)tbuff); 
				tbuff += 2;
				dev->decode_callback(w, h, rgb, 0);
            }
            else if (dev->InfoHeader.biBitCount == BMP_BIT8)
            {
				b = dev->pallet[*tbuff].rgbBlue;
                g = dev->pallet[*tbuff].rgbGreen;
                r = dev->pallet[*tbuff].rgbRed;
                rgb = ((r >> 3) << 11 | (g >> 2) << 5 | (b >> 3));
				dev->decode_callback(w, h,rgb, 0);
            }
        }
    }
	ret = Return_uOK;
	
finish:
    myfree( buf);
    myfree( dev->pallet);
	f_close(dev->fs);
	myfree( dev->fs);
    return ret;
 }




static void rgb16_to_rgb24(uint8_t *src, uint8_t *dst, int w);
static void rgb8_to_rgb32(uint8_t *src, uint8_t *dst, RGBQUAD* pallet, int w);
static void bilinearInterpolation(uint8_t* row1, uint8_t* row2, int x0, int x1, float u, float v, uint8_t out[4], int len) ;

uint8_t bmp_decode_scale(bmp_decode_dev_t *dev, int dstWidth, int dstHeight)
{
    int ret, res, res1, x = 0, y = 0;
    uint8_t*buf0, *buf1, *turn0_buf, *turn1_buf, *temp0, *temp1;
	uint8_t rgba[4];
	uint16_t rgb;
    uint32_t br;
	
	int srcWidth = dev->InfoHeader.biWidth, srcHeight =  dev->InfoHeader.biHeight;
	int start = dev->FileHeader.bfOffBits;
    int Width = calculateRowBtye(dev->InfoHeader.biWidth, dev->InfoHeader.biBitCount);	//计算一行的字节数
	
    buf0 = (uint8_t *)mymalloc( Width);											//申请两行的内存
	buf1 = (uint8_t *)mymalloc( Width);											//申请两行的内存
	turn0_buf = (uint8_t *)mymalloc( dev->InfoHeader.biWidth*4 + 32);			//申请转化成24为格式的内存
	turn1_buf = (uint8_t *)mymalloc( dev->InfoHeader.biWidth*4 + 32);			//申请转化成24为格式的内存
    if (buf0 == NULL || buf1 == NULL || turn0_buf == NULL || turn1_buf == NULL){
        printf("[error] bmp_decode 申请内存失败\n");
        ret = Return_uERR;
        goto finish;
    }
	
	
    for (y = 0; y < dstHeight ; y++)
    {
		// 计算对应的源图像Y坐标
		float srcY = (float)y * (srcHeight - 1) / (dstHeight - 1);
		int y0 = (int)srcY;
		int y1 = (y0 < srcHeight - 1)? y0 + 1 : y0;
		float v = srcY - y0;
		
		// 读取文件
		res = f_lseek((FIL *)dev->fs, start + Width * (srcHeight-1-y0));
        res = f_read((FIL *)dev->fs, buf0, Width, &br);
		res1 = f_lseek((FIL *)dev->fs, start + Width * (srcHeight-1-y1));
		res1 = f_read((FIL *)dev->fs, buf1, Width, &br);
		if (res != FR_OK || res1 != FR_OK){
			printf("[error] bmp_decode 读取图片失败\n");
            ret = Return_uERR;
            goto finish;
        }
		
		if(dev->InfoHeader.biBitCount == BMP_BIT32 || dev->InfoHeader.biBitCount == BMP_BIT24){
			temp0 = buf0;
			temp1 = buf1;
		}
		else if(dev->InfoHeader.biBitCount == BMP_BIT16){
			rgb16_to_rgb24(buf0, turn0_buf, srcWidth);
			rgb16_to_rgb24(buf1, turn1_buf, srcWidth);
			temp0 = turn0_buf;
			temp1 = turn1_buf;
		}
		else if(dev->InfoHeader.biBitCount == BMP_BIT8){
			rgb8_to_rgb32(buf0, turn0_buf, dev->pallet, srcWidth);
			rgb8_to_rgb32(buf1, turn1_buf, dev->pallet, srcWidth);
			temp0 = turn0_buf;
			temp1 = turn1_buf;
		}
		
        for (x = 0; x < dstWidth; x++)
        {
			// 计算对应的源图像X坐标           
            float srcX = (float)x * (srcWidth - 1) / (dstWidth - 1);
            int x0 = (int)srcX;
            int x1 = (x0 < srcWidth - 1)? x0 + 1 : x0;
            float u = srcX - x0;
			if(dev->InfoHeader.biBitCount == 32)
			{
				bilinearInterpolation(temp0, temp1, x0, x1, u, v, rgba, 4);
				rgb = ((rgba[2] >> 3) << 11 | (rgba[1] >> 2) << 5 | (rgba[0] >> 3));
				dev->decode_callback(x, y,rgb, rgba[3]);
			}
			else if(dev->InfoHeader.biBitCount == 8)
			{
				bilinearInterpolation(temp0, temp1, x0, x1, u, v, rgba, 4);
				rgb = ((rgba[2] >> 3) << 11 | (rgba[1] >> 2) << 5 | (rgba[0] >> 3));
				dev->decode_callback(x, y,rgb, 0);
			}
			else
			{
				bilinearInterpolation(temp0, temp1, x0, x1, u, v, rgba, 3);
				rgb = ((rgba[2] >> 3) << 11 | (rgba[1] >> 2) << 5 | (rgba[0] >> 3));
				dev->decode_callback(x, y,rgb, 0);
			}
		}
    }

	ret = Return_uOK;
finish:
    myfree( buf0);
	myfree( buf1);
	myfree( turn0_buf);
	myfree( turn1_buf);
    myfree( dev->pallet);
	f_close(dev->fs);
	myfree( dev->fs);
    return ret;
 }







static void rgb16_to_rgb24(uint8_t *src, uint8_t *dst, int w)
{
	uint16_t *temp = (uint16_t*)src;
	for(int i = 0; i < w; i++)
	{
		uint16_t d = *(temp); temp++;
		*dst = (d & 0x001f) << 3;	dst++;  //b
		*dst = (d & 0x07e0) >> 3;	dst++;	//g
		*dst = (d & 0xf800) >> 8;	dst++;	//r
	}
}

static void rgb8_to_rgb32(uint8_t *src, uint8_t *dst, RGBQUAD* pallet, int w)
{
	RGBQUAD* temp = (RGBQUAD*)dst;
	
	for(int i = 0; i < w; i++)
	{
		temp[i] = pallet[*src]; 
		src++;
	}
}

static void bilinearInterpolation(uint8_t* row1, uint8_t* row2, int x0, int x1, float u, float v, uint8_t out[4], int len) 
{
		unsigned char p00;
		unsigned char p01;
		unsigned char p10;
		unsigned char p11;
		
		for (int c = 0; c < len; c++) 
		{
			// 获取四个邻域像素值
			p00 = row1[x0 * len + c];
			p01 = row1[x1 * len + c];
			p10 = row2[x0 * len + c];
			p11 = row2[x1 * len + c];
			
			// 双线性插值计算
			out[c]= (unsigned char)
				((1 - u) * (1 - v) * p00 +
				u * (1 - v) * p01 +
				(1 - u) * v * p10 +
				u * v * p11);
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




uint8_t bmp_setHeader(Bitmap_Header *hbmp, int width, int height)
{
    int bmpheadsize = sizeof(Bitmap_Header);         	
    memset((uint8_t *)hbmp, 0, sizeof(hbmp));
	
	// 设置信息头
    hbmp->infoHeader.biSize = sizeof(BITMAP_INFO_HEADER);   /* 信息头大小 */
    hbmp->infoHeader.biWidth = width;     					/* bmp的宽度 */
    hbmp->infoHeader.biHeight = height;   					/* bmp的高度 */
    hbmp->infoHeader.biPlanes = 1;        					/* 恒为1 */
    hbmp->infoHeader.biBitCount = 16;     					/* bmp为16位色bmp */
    hbmp->infoHeader.biCompression = BI_BITFIELDS;        	/* 每个象素的比特由指定的掩码决定 */
    hbmp->infoHeader.biSizeImage = hbmp->infoHeader.biHeight * hbmp->infoHeader.biWidth * hbmp->infoHeader.biBitCount / 8;  /* bmp数据区大小 */

	// 设置文件头
    hbmp->fileHeader.bfType = ((uint16_t)'M' << 8) + 'B'; 					/* BM格式标志 */
    hbmp->fileHeader.bfSize = bmpheadsize + hbmp->infoHeader.biSizeImage; 	/* 整个bmp的大小 */
    hbmp->fileHeader.bfOffBits = bmpheadsize; 								/* 到数据区的偏移 */

    hbmp->RGB_MASK[0] = 0X00F800;        /* 红色掩码 */
    hbmp->RGB_MASK[1] = 0X0007E0;        /* 绿色掩码 */
    hbmp->RGB_MASK[2] = 0X00001F;        /* 蓝色掩码 */
	
	return 0;
}























