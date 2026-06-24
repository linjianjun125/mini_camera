#include "linkList.h"
#include "../../system/debug.h"

/*
 * @brief  初始化
 * @param  pxList：链表
 * @return 无
 */
void list_init(LinkList_t* pxList)
{
    if (pxList == NULL)
    {
        printf("[error] list_init传入的链表为空\n");
    }
    pxList->xHeadItem.pxPrev = (LinkList_Item_t*)&(pxList->xHeadItem);
    pxList->xHeadItem.pxNext = (LinkList_Item_t*)&(pxList->xHeadItem);

    pxList->uxNumberOfItems = (size_t)0U;
}


/* 
 * @brief  头部添加链表项
 * @param  pxList：链表
 * @param  pxNewListItem：链表项
 * @return 无
 */
void list_head_add(LinkList_t* const pxList, LinkList_Item_t* const pxNewListItem)
{
    if (pxList == NULL || pxNewListItem == NULL)
    {
        printf("[error] list_head_add传入的链表或链表项为空\n");
    }

    if (List_ListItemIsWithinList(pxList, pxNewListItem))
    {
        printf("[error] list_head_add该列表项已在列表中\n");
        return;
    }

    LinkList_Item_t* const pxHead = (LinkList_Item_t*)&(pxList->xHeadItem);

    pxNewListItem->pxNext = pxHead->pxNext;
    pxNewListItem->pxPrev = pxHead;

    pxHead->pxNext->pxPrev = pxNewListItem;
    pxHead->pxNext = pxNewListItem;

    pxNewListItem->pxContainer = pxList;
    (pxList->uxNumberOfItems)++;
}

/* 
 * @brief  尾部添加链表项
 * @param  pxList：链表
 * @param  pxNewListItem：链表项
 * @return 无
 */
void list_tail_add(LinkList_t* const pxList, LinkList_Item_t* const pxNewListItem)
{
    if (pxList == NULL || pxNewListItem == NULL)
    {
        printf("[error] list_tail_add传入的链表或链表项为空\n");
    }

    if (List_ListItemIsWithinList(pxList, pxNewListItem))
    {
        printf("[error] list_tail_add该列表项已在列表中\n");
        return;
    }

    LinkList_Item_t* const pxHead = (LinkList_Item_t*)&(pxList->xHeadItem);

    pxNewListItem->pxPrev = pxHead->pxPrev;
    pxNewListItem->pxNext = pxHead;

    pxHead->pxPrev->pxNext = pxNewListItem;
    pxHead->pxPrev = pxNewListItem;

    pxNewListItem->pxContainer = pxList;
    (pxList->uxNumberOfItems)++;
}


/* 
 * @brief  获取每一链表项的下一项
 * @param  pxIndexItem：链表项
 * @return 下一项
 */
LinkList_Item_t* list_get_next(LinkList_Item_t* pxIndexItem)
{
    if (pxIndexItem == NULL)
    {
        printf("[error] list_get_next传入的链表项为空\n");
        return NULL;
    }

    LinkList_Item_t* const pxHead = (LinkList_Item_t*)&(pxIndexItem->pxContainer->xHeadItem);
    if (pxIndexItem->pxNext == pxHead)
    {
        return pxIndexItem->pxNext->pxNext;
    }
    else
    {
        return pxIndexItem->pxNext;
    }
}

/*
 * @brief  获取每一链表项的上一项
 * @param  pxIndexItem：链表项
 * @return 上一项
 */
LinkList_Item_t* list_get_prev(LinkList_Item_t* pxIndexItem)
{
    if (pxIndexItem == NULL)
    {
        printf("[error] list_get_prev传入的链表项为空\n");
        return NULL;
    }

    LinkList_Item_t* const pxHead = (LinkList_Item_t*)&(pxIndexItem->pxContainer->xHeadItem);
    if (pxIndexItem->pxPrev == pxHead)
    {
        return pxIndexItem->pxPrev->pxPrev;
    }
    else
    {
        return pxIndexItem->pxPrev;
    }
}





/*
 * @brief  移除某一链表项
 * @param  pxItemToRemove：链表项
 * @return 成功或失败
 */
bool list_remove(LinkList_Item_t* const pxItemToRemove)
{
    LinkList_t* pxList;

    if (pxItemToRemove->pxContainer == NULL)
    {
        printf("[error] list_remove 该链表项pxContainer为空\n");
        return false;
    }

    pxList = pxItemToRemove->pxContainer;

    pxItemToRemove->pxPrev->pxNext = pxItemToRemove->pxNext;
    pxItemToRemove->pxNext->pxPrev = pxItemToRemove->pxPrev;
	
	pxItemToRemove->pvOwner = NULL;
    (pxList->uxNumberOfItems)--;

    return true;
}




















