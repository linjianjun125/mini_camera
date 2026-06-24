#ifndef __FF_EXTEND_H
#define __FF_EXTEND_H

#include "sys.h"
#include "../../middle/linklist/linkList.h"


#define FILE_TYPE_NUM 30
enum
{
    // 文件夹
    FFTYPE_DIR,
    // 图片格式
    FFTYPE_BMP, FFTYPE_JPG, FFTYPE_JPEG, FFTYPE_PNG, FFTYPE_GIF,
    // 音频格式
    FFTYPE_WAV, FFTYPE_MP3, FFTYPE_FLAC,FFTYPE_APE,
    // 视频格式
    FFTYPE_AVI, FFTYPE_MP4,
    // 文本文件
    FFTYPE_TXT, FFTYPE_DOC, FFTYPE_PDF,
    // 其他
    FFTYPE_NONE,
};
typedef int fftype_t;

char* get_parent_directory(char* path);
fftype_t ff_getType(char *fileName);
uint8_t ff_fileCopy(uint8_t *psrc, uint8_t *pdst);
uint8_t ff_folderCopy(uint8_t *psrc, uint8_t *pdst);
uint8_t ff_getFree(char *pdrv, uint32_t *total, uint32_t *free);


#endif
