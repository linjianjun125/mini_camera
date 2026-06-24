#ifndef __BMP_H
#define __BMP_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "../../middle/fatfs/ff.h"


/* 图象数据颜色的类型 */
#define BMP_BIT1        1
#define BMP_BIT2        2
#define BMP_BIT8        8
#define BMP_BIT16       16
#define BMP_BIT24       24
#define BMP_BIT32       32

/* 图象数据压缩的类型 */
#define BI_RGB          0       /* 没有压缩.RGB 5,5,5 */
#define BI_RLE8         1       /* 每个象素8比特的RLE压缩编码，压缩格式由2字节组成(重复象素计数和颜色索引) */
#define BI_RLE4         2       /* 每个象素4比特的RLE压缩编码，压缩格式由2字节组成 */
#define BI_BITFIELDS    3       /* 每个象素的比特由指定的掩码决定 */

// 文件头
typedef __packed struct {
    uint16_t bfType;                // 文件类型
    uint32_t bfSize;                // 文件大小
    uint16_t bfReserved1;           // 保留
    uint16_t bfReserved2;           // 保留
    uint32_t bfOffBits;             // 数据区偏移量
}BITMAP_FILE_HEADER;



// 位图信息头
typedef __packed struct
{
    uint32_t biSize;                // 信息头大小
    uint32_t biWidth;               // 图像的宽度
    uint32_t biHeight;              // 图像的高度
    uint16_t biPlanes;              // 颜色位数恒为1
    uint16_t biBitCount;            // 像素占bit位:1/4/8/16/24/32
    uint32_t biCompression;			// 压缩类型
    uint32_t biSizeImage;			// 数据区大小
    uint32_t biXPelsPerMeter;
    uint32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
}BITMAP_INFO_HEADER; 

// 调色板
typedef __packed struct
{
    uint8_t rgbBlue; 
    uint8_t rgbGreen; 
    uint8_t rgbRed;
    uint8_t rgbReserved; 
}RGBQUAD;

typedef __packed struct
{ 
    BITMAP_FILE_HEADER fileHeader;
    BITMAP_INFO_HEADER infoHeader;  
    uint32_t RGB_MASK[3];       /* 调色板用于存放RGB掩码 */
}Bitmap_Header; 





struct bmp_decode_dev_t;
typedef  struct bmp_decode_dev_t
{
    BITMAP_FILE_HEADER FileHeader;
    BITMAP_INFO_HEADER InfoHeader;
	RGBQUAD* pallet;
    int ImgWidth;
    int ImgHeight;
    FIL* fs;
	void (*decode_callback)(int x, int y, uint16_t rgb, uint8_t a);
}bmp_decode_dev_t;



uint8_t bmp_decode_prepare(bmp_decode_dev_t* dev, char* fname, void (*decode_callback)(int x, int y, uint16_t rgb, uint8_t a));
uint8_t bmp_decode(bmp_decode_dev_t *dev);
uint8_t bmp_decode_scale(bmp_decode_dev_t *dev, int dst_w, int dst_h);
uint16_t color_blendRGB565(uint16_t bgcolor, uint16_t setcolor, uint8_t alpha);

uint8_t bmp_setHeader(Bitmap_Header *hbmp, int width, int height);


#endif
