#ifndef __MUSIC_INFO_H
#define __MUSIC_INFO_H

#include "../../middle/linklist/linkList.h"
#include "../../middle/fatfs/ex/ff_extend.h"
#include "../../middle/fatfs/ff.h"

typedef struct file_info_t
{
    LinkList_Item_t ListItem;
    char name[128];
    int type;
}file_info_t;

typedef struct 
{
    LinkList_t List;
    file_info_t* CurFileInfo;
}fileInfos_t;

void file_info_init(fileInfos_t *fileInfos);
void file_info_reset(fileInfos_t *fileInfos);
void file_info_print(file_info_t* info);
void file_info_print_all(fileInfos_t *fileInfos);
file_info_t* file_info_add(fileInfos_t *fileInfos, char name[], int type);
void file_info_remove(file_info_t* file_info);
file_info_t* file_info_get_next(fileInfos_t *fileInfos);
file_info_t* file_info_get_prev(fileInfos_t *fileInfos);
void file_info_set_index(fileInfos_t *fileInfos, file_info_t* info);

uint8_t file_info_dir_scan(fileInfos_t *fileInfos, char* dir);


#endif


