#ifndef __FONTS_H
#define __FONTS_H

#include "sys.h"

#define FONTINFOADDR        (0)  // 字库起始地址
#define FONT_OK				(0xffff0000)
#define FONT_ERR			(0x0000ffff)

typedef struct
{
	uint8_t font_size;		// 字体大小
	char* path;				// 字库路径
	uint8_t coding;			// 字库编码
	uint32_t status;		// 字库的状态
	uint32_t mem_addr;   	// 存储的地址
	uint32_t addr;   		// 字库的地址
    uint32_t size;  		// 字库的大小
}fontInfo_t;
extern fontInfo_t 	fontInfo[5];




uint8_t fonts_init(void);
uint8_t font_updata(fontInfo_t *font);
void font_getFontData(uint8_t *code, uint8_t *mat, uint8_t size);// 点阵字库

#endif

