#ifndef __LINK_LIST_H
#define __LINK_LIST_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
struct LinkList_t;

typedef struct LinkList_Item_t
{
    struct LinkList_Item_t* pxPrev;
    struct LinkList_Item_t* pxNext;
    struct LinkList_t* pxContainer;
    void* pvOwner;
}LinkList_Item_t;

typedef struct LinkList_t
{
    size_t uxNumberOfItems;
    LinkList_Item_t  xHeadItem;
} LinkList_t;



void list_init(LinkList_t* pxList);
void list_head_add(LinkList_t* const pxList, LinkList_Item_t* const pxNewListItem);
void list_tail_add(LinkList_t* const pxList, LinkList_Item_t* const pxNewListItem);
LinkList_Item_t* list_get_next(LinkList_Item_t* pxIndexItem);
LinkList_Item_t* list_get_prev(LinkList_Item_t* pxIndexItem);

bool list_remove(LinkList_Item_t* const pxItemToRemove);

#define List_InitListItem(pxListItem)							((pxListItem)->pxContainer = NULL)

#define List_GetListFirstItem(pxList)                     		((pxList)->xHeadItem.pxNext)
#define List_GetListEndItem(pxList)                       		((pxList)->xHeadItem.pxPrev)

#define List_GetOwner(pxListItem)                               ((pxListItem)->pvOwner)
#define List_SetOwner(pxListItem, Owner)                        ((pxListItem)->pvOwner = (void*)(Owner))

#define List_ListIsEmpty(pxList)                          	    (((pxList)->uxNumberOfItems == (size_t)0) ? true : false)
#define List_NumberOfItems(pxList )                 	        ((pxList)->uxNumberOfItems)

#define List_ListItemIsWithinList(pxList, pxListItem)     	    (((pxListItem)->pxContainer == (pxList)) ? true : false)
#define List_ListItemContainer(pxListItem )                	    ((pxListItem)->pxContainer)
#define List_HeadFor(pxList, pxListItem)                    	for(pxListItem = List_GetListFirstItem(pxList); \
																	pxListItem != (&(pxList)->xHeadItem); \
																	pxListItem = pxListItem->pxNext)
#define List_TailFor(pxList, pxListItem)                    	for(pxListItem = List_GetListEndItem(pxList); \
																	pxListItem != (&(pxList)->xHeadItem); \
																	pxListItem = pxListItem->pxPrev)






#endif

