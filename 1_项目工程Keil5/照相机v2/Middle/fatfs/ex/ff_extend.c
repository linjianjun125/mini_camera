#include "ff_extend.h"
#include <stdlib.h>
#include <string.h>

#include "../../system/debug.h"
#include "../../middle/fatfs/ff.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/linklist/linkList.h"

fftype_t FILE_TYPE[FILE_TYPE_NUM] = 
{
    FFTYPE_BMP, FFTYPE_JPG, FFTYPE_JPEG,FFTYPE_GIF,FFTYPE_PNG,
    FFTYPE_WAV, FFTYPE_MP3, FFTYPE_FLAC,FFTYPE_APE,
    FFTYPE_AVI, FFTYPE_MP4,
    FFTYPE_TXT, FFTYPE_DOC, FFTYPE_PDF
};

char *FILE_TYPE_TABLE[FILE_TYPE_NUM] = {
    "BMP", "JPG","JPEG","GIF","PNG",
    "WAV", "MP3","FLAC","APE",
    "AVI", "MP4",
    "TXT", "DOC", "PDF"
};

/******************************************************************************************
                                          获取上级目录
 *****************************************************************************************/
/* 获取路径的上级目录（直接修改输入路径） */
char* get_parent_directory(char* path)
{
    if (path == NULL) {
        return NULL;
    }

    size_t len = strlen(path);
    if (len == 0) {
        return path;
    }

    // 处理路径末尾的斜杠
    while (len > 0 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
        path[--len] = '\0';
    }

    // 如果路径为空或只有驱动器号，返回原路径
    if (len == 0) {
        return path;
    }

    // 查找最后一个路径分隔符
    char* last_slash = NULL;
    for (int i = len - 1; i >= 0; i--) {
        if (path[i] == '/' || path[i] == '\\') {
            last_slash = &path[i];
            break;
        }
    }

    // 如果找到分隔符，截断路径
    if (last_slash != NULL) {
        // 处理根目录的情况 (例如 "0:/")
        if (last_slash == path && (len >= 2 && path[1] == ':')) {
            // 保持根目录不变
        }
        else {
            *last_slash = '\0';
            // 处理路径末尾的斜杠
            len = strlen(path);
            while (len > 0 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
                path[--len] = '\0';
            }
        }
    }
    else {
        // 如果没有找到分隔符，返回空路径（当前目录的父目录）
        path[0] = '\0';
    }

    return path;
}






/******************************************************************************************
                                           获取文件类型
 *****************************************************************************************/
static uint8_t char_upper(uint8_t c);

fftype_t ff_getType(char *pcName)
{
    int i, len;
    char *temp;
    char typeName[5] = {'\0'};

    len = strlen(pcName);
    temp = pcName + len - 1;

    // 找到后缀名起始位置'.'
    for (i = len - 1; i >= 0; i--)
    {
        if (*temp == '.')
            break;
        temp--;
    }
    if (i == -1)
    {
        return FFTYPE_DIR;
    }

    // 找到文件后缀名
    for (i = 0; i < 5; i++)
    {
        temp++;
        if (*temp != '\0')
        {
            typeName[i] = char_upper(*temp); // 转为大写
        }
        else
            break;
    }

    // 文件类型判断
    for (i = 0; i < FILE_TYPE_NUM; i++)
    {
        if (strcmp((const char *)FILE_TYPE_TABLE[i], typeName) == 0)
            return FILE_TYPE[i];
    }

    return FFTYPE_NONE;
}

static uint8_t char_upper(uint8_t c)
{
    if (c < 'A')
        return c;

    if (c >= 'a')
        return c - 0x20;
    else
        return c;
}



/******************************************************************************************
                                           文件复制
 *****************************************************************************************/
uint8_t ff_fileCopy(uint8_t *psrc, uint8_t *pdst)
{
    uint8_t res;
    uint16_t br, bw = 0;
    FIL *fsrc, *fdst = 0;
    uint8_t *fbuf = 0;

    fsrc = (FIL *)mymalloc(sizeof(FIL));
    fdst = (FIL *)mymalloc(sizeof(FIL));
    fbuf = (uint8_t *)mymalloc(8192);
    if (fsrc == NULL || fdst == NULL || fbuf == NULL)
    {
        printf("申请内存失败\n");
        return Return_uERR;
    }
        
    res = f_open(fsrc, (const TCHAR *)psrc, FA_READ | FA_OPEN_EXISTING);   
    if (res != FR_OK)
    {
        printf("打开src文件失败\n");
        return Return_uERR;
    }
    res = f_open(fdst, (const TCHAR *)pdst, FA_WRITE | FA_CREATE_ALWAYS);  
    if (res != FR_OK)
    {
        printf("打开dst文件失败\n");
        return Return_uERR;
    }

    while (res == 0) 
    {
        res = f_read(fsrc, fbuf, 8192, (UINT *)&br);

        if (res || br == 0)
            break;

        res = f_write(fdst, fbuf, (UINT)br, (UINT *)&bw);

        if (res || bw < br)
            break;
    }

    printf("%s复制到%s成功\n", psrc,pdst);

    f_close(fsrc);
    f_close(fdst);
    myfree(fsrc); 
    myfree(fdst);
    myfree(fbuf);
    return res;
}



/******************************************************************************************
                                          文件夹复制
 *****************************************************************************************/
#define MAX_PATHNAME_DEPTH      512 
uint8_t ff_folderCopy(uint8_t *psrc, uint8_t *pdst)
{
    uint8_t res = 0;
    FILINFO *finfo = 0; 
    DIR *srcdir = 0;    
    uint8_t *dstPathName = 0, *srcPathName = 0;


    srcdir = (DIR *)mymalloc(sizeof(DIR));  
    finfo = (FILINFO *)mymalloc(sizeof(FILINFO));
    dstPathName = mymalloc(MAX_PATHNAME_DEPTH);
    srcPathName = mymalloc(MAX_PATHNAME_DEPTH);
    if (srcdir == NULL || finfo == NULL || dstPathName == NULL || srcPathName == NULL)
    {
        printf("申请内存失败\n");
        return Return_uERR;
    }

    res = f_opendir(srcdir, (const TCHAR *)psrc); 
    if (res != FR_OK)
    {
        printf("打开文件夹%s失败\n", psrc);
        return Return_uERR;
    }
    
    while(1)
    {
        res = f_readdir(srcdir, finfo);
        if (finfo->fname[0] == 0 || res != FR_OK)
            break;

        if (finfo->fattrib & 0X20)  
        {
            memset(srcPathName, '\0', MAX_PATHNAME_DEPTH);
            strcat((char *)srcPathName, (const char *)psrc);    
            strcat((char *)srcPathName, (const char *)"/");
            strcat((char *)srcPathName, (const char *)finfo->fname);

            memset(dstPathName, '\0', MAX_PATHNAME_DEPTH);
            strcat((char *)dstPathName, (const char *)pdst);
            strcat((char *)dstPathName, (const char *)"/");
            strcat((char *)dstPathName, (const char *)finfo->fname);

            //printf("%s===%s\n", srcPathName, dstPathName);
            ff_fileCopy(srcPathName, dstPathName);
        }
        
    }

    f_closedir(srcdir);
    myfree(dstPathName);
    myfree(srcPathName);
    myfree(srcdir);
    myfree(finfo);

    return Return_uERR;
}



/******************************************************************************************
                                           磁盘容量
 *****************************************************************************************/
uint8_t ff_getFree(char *pdrv, uint32_t *total, uint32_t *free)
{
    FATFS *fs1;
    uint8_t res;
    uint32_t fre_clust = 0, fre_sect = 0, tot_sect = 0;

    res = (uint32_t)f_getfree((const TCHAR *)pdrv, (DWORD *)&fre_clust, &fs1);

    if (res == 0)
    {
        tot_sect = (fs1->n_fatent - 2) * fs1->csize;    // 得到总扇区数
        fre_sect = fre_clust * fs1->csize;              // 得到空闲扇区数
#if FF_MAX_SS!=512  
        tot_sect *= fs1->ssize / 512;       // 得到总扇区数
        fre_sect *= fs1->ssize / 512;       // 得到空闲扇区数
#endif
        *total = tot_sect >> 1;             // 单位为KB
        *free = fre_sect >> 1;              // 单位为KB
    }

    return res;
}



















