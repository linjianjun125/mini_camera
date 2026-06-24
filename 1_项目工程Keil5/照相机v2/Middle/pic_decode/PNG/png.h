#ifndef __PNG_H
#define __PNG_H


#include "sys.h"


#define CHUNK_TYPE_IHDR 0x49484452      // 文件头
#define CHUNK_TYPE_PLTE 0x504c5445      // 调色板数据块
#define CHUNK_TYPE_IDAT 0x49444154      // 图像数据块
#define CHUNK_TYPE_IEND 0x49454e44      // 图像结束块

#define CHUNK_TYPE_pHYs 0x70485973      // 物理像素尺寸数据块
#define CHUNK_TYPE_iCCP 0x67434350      // 
#define CHUNK_TYPE_gAMA 0x67414d41      // 图像γ数据块
#define CHUNK_TYPE_cHRM 0x6348524d      // 基色和白色度数据块
#define CHUNK_TYPE_tRNS 0x74524e53      // 图像透明数据块
#define CHUNK_TYPE_bKGD 0x00000000      // 背景颜色数据块
#define CHUNK_TYPE_hiST 0x00000000      // 图像直方图数据块
#define CHUNK_TYPE_sBIT 0x00000000      // 压缩文本数据块
#define CHUNK_TYPE_tEXt 0x00000000      // 文本信息数据块
#define CHUNK_TYPE_zTXt 0x00000000      // 压缩文本数据块
#define CHUNK_TYPE_tIME 0x00000000      // 图像最后修改时间数据块



typedef __packed struct 
{
    uint32_t chunkLength;
    uint32_t chunkType;
}CHUNK_INFO;


typedef __packed struct 
{
   uint32_t crc;
}CHUNK_CRC;



typedef __packed struct 
{
    uint32_t pngSignature1;
    uint32_t pngSignature2;
    CHUNK_INFO chunkInfo;
    uint32_t width;
    uint32_t height;
    uint8_t bitDepth;
    uint8_t colorType;
    uint8_t compressionMethod;  // 压缩方法
    uint8_t filterMethod;       // 滤波器方法
    uint8_t interlaceMethod;    // 隔行扫描方法
}PNG_IHDR;






































#endif
