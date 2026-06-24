#include "png.h"
#include "draw_picture.h"

#include "ff.h"
#include "malloc.h"
#include "usart.h"



uint8_t drawPNG(draw_dev_t *dev, char *fileName)
{
    return 0;
    // FIL *ftemp;
    // uint8_t res;
    // uint32_t br;
    // uint32_t i =0, j = 0;
    // uint8_t *fbuff, *tbuff;
    // PNG_IHDR pngInfo;
    // uint32_t len;
    // CHUNK_INFO chunkInfo;

    // // 申请内存
    // ftemp = (FIL *)mymalloc(SRAMIN, sizeof(FIL));
    // if (ftemp == NULL)
    // {
    //     printf("picture:申请内存失败\n");
    // }

    // // 获取文件信息
    // f_open(ftemp, fileName, FA_READ);
    // res = f_read(ftemp, &pngInfo, sizeof(pngInfo), &br);

    // printf("文件标识%x\n", BIG_LITTLE_SWAP32(pngInfo.pngSignature1));
    // printf("文件标识%x\n", BIG_LITTLE_SWAP32(pngInfo.pngSignature2));
    // printf("数据块的长度%d\n", BIG_LITTLE_SWAP32(pngInfo.chunkInfo.chunkLength));
    // printf("数据块的类型%x\n", BIG_LITTLE_SWAP32(pngInfo.chunkInfo.chunkType));
    // printf("图像的宽度%d\n", BIG_LITTLE_SWAP32(pngInfo.width));
    // printf("图像的高度%d\n", BIG_LITTLE_SWAP32(pngInfo.height));
    // printf("图像的深度%d\n", pngInfo.bitDepth);
    // printf("图像的颜色类型%d\n", pngInfo.colorType);
    // printf("图像的压缩方法%d\n", pngInfo.compressionMethod);
    // printf("图像的滤波器方法%d\n", pngInfo.filterMethod);
    // printf("图像的隔行扫描方法%d\n", pngInfo.interlaceMethod);

    // len += 8 + sizeof(CHUNK_INFO) + BIG_LITTLE_SWAP32(pngInfo.chunkInfo.chunkLength) + sizeof(CHUNK_CRC);

    // while(1)
    // {
    //     f_lseek(ftemp, len);
    //     f_read(ftemp, &chunkInfo, sizeof(CHUNK_INFO), &br);

    //     printf("\n数据块的长度%d\n", BIG_LITTLE_SWAP32(chunkInfo.chunkLength));
    //     printf("数据块的类型%x\n", BIG_LITTLE_SWAP32(chunkInfo.chunkType));

    //     len += sizeof(CHUNK_INFO) + BIG_LITTLE_SWAP32(chunkInfo.chunkLength) + sizeof(CHUNK_CRC);

    //     if(BIG_LITTLE_SWAP32(chunkInfo.chunkType) == CHUNK_TYPE_IEND)
    //     {
    //         break;
    //     }
    // }

}

