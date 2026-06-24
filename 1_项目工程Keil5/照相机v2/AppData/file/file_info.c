#include "file_info.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/linklist/linkList.h"
#include "../../system/debug.h"




/*
 * @brief  初始化
 * @param  无
 * @return 无
 */
void file_info_init(fileInfos_t *fileInfos)
{
	list_init(&fileInfos->List);
}

/*
 * @brief  清空
 * @param  无
 * @return 无
 */
void file_info_reset(fileInfos_t *fileInfos)
{
	LinkList_Item_t* Item;
	List_HeadFor(&fileInfos->List, Item)
	{
		file_info_remove((file_info_t*)List_GetOwner(Item));
	}
}

/*
 * @brief  打印文件信息
 * @param  info 文件信息
 * @return 无
 */
void file_info_print(file_info_t* info)
{
	if (info == NULL)
	{
		printf("[error] file_info_print传入的是空指针\n");
		return;
	}

	printf("[info] file_info_print\n name:%s, type:%d\n", info->name, info->type);
}

/*
 * @brief  打印文件信息
 * @param  无
 * @return 无
 */
void file_info_print_all(fileInfos_t *fileInfos)
{
	LinkList_Item_t* Item;
	file_info_t* info;
	List_HeadFor(&fileInfos->List, Item)
	{
		info = (file_info_t*)List_GetOwner(Item);
		printf("[info] name:%s, type:%d\n", info->name, info->type);
	}
}


/*
 * @brief  添加文件信息
 * @param  name：名字
 * @param  type：类型
 * @return 无
 */
file_info_t* file_info_add(fileInfos_t *fileInfos, char name[], int type)
{
	file_info_t* info = (file_info_t*)mymalloc(sizeof(file_info_t));
	if (info == NULL)
	{
		printf("[error] file_info_add内存分配失败\n");
		return NULL;
	}

	sprintf(info->name, "%s", name);
	info->type = type;
	
	List_InitListItem(&info->ListItem);
	List_SetOwner(&info->ListItem, info);
	list_tail_add(&fileInfos->List, &info->ListItem);

	return info;
}

/*
 * @brief  移除某一项文件信息
 * @param  file_info：文件信息项
 * @return 无
 */
void file_info_remove(file_info_t* file_info)
{
	if (file_info == NULL)
	{
		printf("[error] file_info_remove传入的是空指针\n");
		return;
	}

	list_remove(&file_info->ListItem);
	myfree(file_info);
}


/*
 * @brief  获取下一文件信息项
 * @param  无
 * @return 文件信息项
 */
file_info_t* file_info_get_next(fileInfos_t *fileInfos)
{

	if (List_ListIsEmpty(&fileInfos->List))
	{
		printf("[error] file_info_get_next当前文件链表为空\n");
	}


	if (fileInfos->CurFileInfo == NULL)
	{
		fileInfos->CurFileInfo = (file_info_t*)List_GetOwner(List_GetListFirstItem(&fileInfos->List));
	}

	fileInfos->CurFileInfo = (file_info_t*)List_GetOwner(list_get_next(&fileInfos->CurFileInfo->ListItem));

	return fileInfos->CurFileInfo;
}

/*
 * @brief  获取上一文件信息项
 * @param  无
 * @return 文件信息项
 */
file_info_t* file_info_get_prev(fileInfos_t *fileInfos)
{

	if (List_ListIsEmpty(&fileInfos->List))
	{
		printf("[error] file_info_get_next当前文件链表为空\n");
	}

	if (fileInfos->CurFileInfo == NULL)
	{
		fileInfos->CurFileInfo = (file_info_t*)List_GetOwner(List_GetListFirstItem(&fileInfos->List));
	}

	fileInfos->CurFileInfo = (file_info_t*)List_GetOwner(list_get_prev(&fileInfos->CurFileInfo->ListItem));

	return fileInfos->CurFileInfo;
}

/*
 * @brief  设置当前文件信息项索引
 * @param  文件信息项
 * @return 无
 */
void file_info_set_index(fileInfos_t *fileInfos, file_info_t* info)
{
	fileInfos->CurFileInfo = info;
}



/*
 * @brief  把某一目录下的文件添加到链表
 * @param  dir：目录
 * @return 状态
 */
uint8_t file_info_dir_scan(fileInfos_t *fileInfos, char* dir)
{
    uint8_t res;
    DIR fileDir;
	FILINFO finfo;
	uint8_t pvReturn;
	
    res = f_opendir(&fileDir, (const TCHAR *)dir);
    if (res != FR_OK)
    {
        printf("[error] 打开文件目录%s失败\n", dir);
		pvReturn = Return_uERR;
        goto error;
    }

    while (1)
    {
        res = f_readdir(&fileDir, &finfo);
        if (res != FR_OK)
        {
            printf("[error] 文件读取错误\n");
			pvReturn = Return_uERR;
            goto error;
        }
        if (finfo.fname[0] == 0)
        {
            //printf("读取完毕\n");
            break;
        }
		
		file_info_add(fileInfos, finfo.fname, ff_getType(finfo.fname));
    }
	
	file_info_print_all(fileInfos);
    pvReturn = Return_uOK;

error:
	f_closedir(&fileDir);
    return pvReturn;
}





