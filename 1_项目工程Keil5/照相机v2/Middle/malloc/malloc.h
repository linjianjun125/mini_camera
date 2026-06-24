#ifndef __MALLOC_H
#define __MALLOC_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/*!< 内存池定义 >!*/
#define SRAMBANK                4  
#define SRAMIN                  0                   
              
/*!< 内存管理表类型 >!*/
#define MT_TYPE     uint32_t

/*!< 内部AXI内存池-512KB >!*/
#define MEM0_MAX_SIZE           420 * 1024                        	// 内存池的大小
#define MEM0_BLOCK_SIZE         64                               	// 内存块的大小   
#define MEM0_ALLOC_TABLE_SIZE   MEM0_MAX_SIZE / MEM0_BLOCK_SIZE  	// 内存块的数量


/*!< 内存管理控制器 >!*/
struct _m_mallco_dev
{
    uint8_t *membase;         		/* 内存池 */
	MT_TYPE *memmapbase;         	/* 内存管理状态表 */
	uint32_t memsize; 				/* 内存池的大小 */
	uint32_t memblock_size;			/* 内存块的大小 */
	uint32_t memblock_num;			/* 内存块的数量 */
    uint8_t  memrdy;          		/* 内存管理是否就绪 */
};
extern struct _m_mallco_dev *mallco_dev[SRAMBANK];

void my_mem_init(uint8_t memx);                         /* 内存管理初始化函数 */
uint16_t my_mem_perused(uint8_t memx) ;                 /* 获得内存使用率  */
void my_mem_set(void *s, uint8_t c, uint32_t count);    /* 设置内存 */
void my_mem_copy(void *des, void *src, uint32_t n);     /* 复制内存 */
uint32_t my_mem_malloc(uint8_t memx, uint32_t size);    /* 内存分配 */
uint8_t my_mem_free(uint8_t memx, uint32_t offset);     /* 内存释放 */


/* 用户调用函数 */
void _myfree(uint8_t memx, void *ptr);                   /* 内存释放(外部调用) */
void *_mymalloc(uint8_t memx, uint32_t size);            /* 内存分配(外部调用) */
void *_myrealloc(uint8_t memx, void *ptr, uint32_t size);/* 重新分配内存(外部调用) */

#define mymalloc(size)             	_mymalloc(0, size)
#define myfree(p)                  	_myfree(0, p)
#define myrealloc(p, size)      	_myrealloc(0, p, size)


#endif



