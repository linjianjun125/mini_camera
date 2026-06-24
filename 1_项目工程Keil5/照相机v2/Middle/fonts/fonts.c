#include "fonts.h"
#include <string.h>
#include "../../system/debug.h"
#include "../../system/delay.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/fatfs/ff.h"
#include "../../devices/nor_flash/norflash.h"

#define font1_addr		(FONTINFOADDR) 
#define font2_addr		(FONTINFOADDR + 180*1024) 
#define font3_addr		(FONTINFOADDR + 180*1024 + 570*1024) 
#define font4_addr		(FONTINFOADDR + 180*1024 + 570*1024 + 750*1024) 
#define font5_addr		(FONTINFOADDR + 180*1024 + 570*1024 + 750*1024 + 1690*1024) 


fontInfo_t 	fontInfo[5] = 
{
	{.font_size = 8,  .path = "0:/SYSTEM/FONT/UNIGBK.BIN", .coding = 0, .mem_addr = font1_addr},
	{.font_size = 12, .path = "0:/SYSTEM/FONT/GBK12.FON",  .coding = 0, .mem_addr = font2_addr},
	{.font_size = 16, .path = "0:/SYSTEM/FONT/GBK16.FON",  .coding = 0, .mem_addr = font3_addr},
	{.font_size = 24, .path = "0:/SYSTEM/FONT/GBK24.FON",  .coding = 0, .mem_addr = font4_addr},
	{.font_size = 32, .path = "0:/SYSTEM/FONT/GBK32.FON",  .coding = 0, .mem_addr = font5_addr},
};




uint8_t fonts_init(void)
{
	fontInfo_t 	temp;
	
	for(int i = 0; i < 5; i++)
	{
		norflash_read_data((void*)(&temp), fontInfo[i].mem_addr, sizeof(fontInfo_t));
		
		if(temp.status != FONT_OK)
		{
			printf("[info] 正在更新字库%s\n", fontInfo[i].path);
			if(font_updata(&fontInfo[i])==Return_uERR)
			{
				printf("字库%s下载失败\n", fontInfo[i].path);
			}
		}
		else
		{
			fontInfo[i].addr = temp.addr;
			fontInfo[i].size = temp.size;
		}
	}
	
	printf("[info] 字库初始化成功\n");
	return Return_uOK;
}




uint8_t font_updata(fontInfo_t *font)
{
	FIL *fs;
	uint8_t res, Ret;	
	uint32_t offx = 0, br;
	uint8_t *buf;
	int progress = 0;
	int temp = 0;

	// 申请内存
	fs = (FIL *)mymalloc( sizeof(FIL));
	buf = (uint8_t*)mymalloc( 4096);
    if (fs == NULL || buf == NULL)	
	{	
		printf("[error] font_updata 申请内存失败\n");
		Ret = Return_uERR;
        goto error;
	}	

	// 打开文件	
	res = f_open(fs, (const TCHAR *)font->path, FA_READ);
	if (res != FR_OK)
	{
		printf("[error] font_updata 打开%s文件失败\n", font->path);
		Ret = Return_uERR;
		goto error;
	}
	
	// 擦除扇区
	font->size = fs->obj.objsize;
	font->addr = font->mem_addr + sizeof(fontInfo_t);
	norflash_erase_data(font->addr, font->size);
	
	// 更新字库
	while (res == FR_OK)  
	{
		res = f_read(fs, buf, 4096, (UINT *)&br); 
		if (res != FR_OK){
			printf("[error] font_updata 文件读取失败\n");
			goto error;
		}     
		norflash_write_data(buf, offx + font->addr, br); 
		
		temp = offx *100 / fs->obj.objsize;
		if(temp > progress)
		{
			progress = temp;
			printf("[info] font_updata 更新进度%d\n", progress);
		}
		offx += br;
		if (br < 4096)	
			break;
	}
	
	
	font->status = FONT_OK;
	norflash_write_data((void*)font, font->mem_addr, sizeof(fontInfo_t)); 
	
	
	Ret = Return_uOK;

error:
	myfree( fs);
	myfree( buf);
	return Ret;
}










 /******************************************************************************************
 *
 *                                          获取汉字点阵数据
 *
 *******************************************************************************************/
/**
 * @brief  获取汉字点阵数据
 * @param  code: 当前汉字编码(GBK码)
 * @param  mat: 当前汉字点阵数据存放地址
 * @param  size: 字体大小
 * @retval 无
 */
void font_getFontData(uint8_t *code, uint8_t *mat, uint8_t size)
{
    uint64_t fontoffx;
    uint16_t csize = (size / 8 + ((size % 8) ? 1 : 0)) * size;
    uint8_t FontH = *code;
    uint8_t FontL = *(++code);
	
	/*!< GBK编码 >!*/
    if (FontH >= 0x81 && FontH <= 0xfe && FontL >= 40 && FontL <= 0xfe && FontL != 0X7f)
    {
		if(FontL < 0x7f)	fontoffx = ((FontH - 0x81)*190 + FontL - 0x40) * csize;
		if(FontL > 0x80)	fontoffx = ((FontH - 0x81)*190 + FontL - 0x41) * csize;
    }
	/*!< 其他编码 >!*/
	else
	{
		memset(code, '\0', csize);
		return;
	}


    switch (size)
    {
        case 12:
            norflash_read_data(mat, fontoffx + fontInfo[1].addr, csize);
            break;

        case 16:
            norflash_read_data(mat, fontoffx + fontInfo[2].addr, csize);
            break;

        case 24:
            norflash_read_data(mat, fontoffx + fontInfo[3].addr, csize);
            break;
        
        case 32:
            norflash_read_data(mat, fontoffx + fontInfo[4].addr, csize);
            break;
    }
}



