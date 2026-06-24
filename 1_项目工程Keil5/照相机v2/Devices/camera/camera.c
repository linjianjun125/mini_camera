#include "camera.h"
#include "camera_sccb.h"
#include "camera_dcmi.h"
#include "camera_dma.h"
#include "camera_ov5640.h"
#include "../../system/delay.h"
#include "../../middle/malloc/malloc.h"
#include "../../middle/fatfs/ff.h"
#include "../../middle/pic_decode/bmp/bmp.h"
#include "../../middle/fatfs/ex/ff_extend.h"
#include "../../devices/lcdmcu/lcdmcu.h"
#include "../../devices/rng/rng.h"

#define Camera_Width    	(240)					// 照相机的显示宽度
#define Camera_Height   	(320)					// 照相机的显示高度
#define Camera_Dma_Size 	(240*160)				// DMA每次传输的大小
#define Camera_Dma_Times 	(Camera_Width*Camera_Height/Camera_Dma_Size)	// 传输完一次的次数

/******************************************************************
                             初始化
********************************************************************/
/*
 * @brief  照相机初始化配置
 * @param  无
 * @return 无
 */
uint8_t camera_init(void)
{
	/*!< 初始化 >!*/
	camera_dcmi_init();
	
	/*!< 初始化 0v5640>!*/
	uint8_t res = ov5640_init();	
	if(res == 1)
	{
		return 1;
	}
	
	/*!< OV5640 配置 >!*/
	ov5640_rgb565_mode();           			// RGB565模式
    ov5640_focus_init();            			// 自动对焦初始化
    ov5640_light_mode(0);           			// 自动模式
    ov5640_color_saturation(3);     			// 色彩饱和度0
    ov5640_brightness(4);           			// 亮度0
    ov5640_contrast(3);             			// 对比度0 
    ov5640_sharpness(33);           			// 自动锐度
    ov5640_focus_constant();        			// 启动持续对焦
	ov5640_image_window_set(0, 0, 2592, 1944);	// ISP大小
	
	ov5640_close();
	
	return 0;
}







/*****************************************************************************
                                显示
*****************************************************************************/
static uint16_t *camera_buff_ptr = NULL;
static void camera_dcmi_callback_func(void);
static void camera_dma_rx_callback_func(void);
static int camera_dma_i = 0;
static int camera_show_status = 0;	// 0;显示中 1;正在退出显示 2;已经退出显示

/*
 * @brief  照相机显示初始化
 * @param  无
 * @return 无
 */
void camera_show_init(void)
{
	/*!< 初始化 >!*/
    camera_dma_init(0);
	camera_buff_ptr = lcdmcu_dev.buff;
	camera_dcmi_callback = camera_dcmi_callback_func;
	camera_dma_rx_callback = camera_dma_rx_callback_func;
	
	/*!< 设置 0v5640>!*/	
	ov5640_rgb565_mode();
	
	ov5640_outsize_set(320, 0, Camera_Width, Camera_Height);
}

/*
 * @brief  照相机显示图片开始
 * @param  无
 * @return 无
 */
uint8_t camera_show_start(void)
{
	camera_show_status = 0;
	camera_dma_i = 0;
	camera_dcmi_start();
	camera_dma_start((uint32_t)(camera_buff_ptr), 0, Camera_Dma_Size/2);
	
	return 0;
}


/*
 * @brief  照相机显示图片退出
 * @param  无
 * @return 无
 */
uint8_t camera_show_exit(void)
{
	camera_show_status = 1;
	while(camera_show_status != 2);
	
	return 0;
}

/*
 * @brief  回调函数(图片数据DMA传输完成)
 * @param  无
 * @return 无
 */
static void camera_dma_rx_callback_func(void)
{
	// DCMI的数据长度32位，输出的数据长度16位
	camera_dma_i++;
	if(camera_dma_i >= Camera_Dma_Times)
	{
		camera_dma_i = 0;
	}
	camera_dma_start((uint32_t)((uint16_t*)camera_buff_ptr + Camera_Dma_Size*camera_dma_i), 0, Camera_Dma_Size/2);
}

/*
 * @brief  回调函数(图片数据DCMI一帧数据传输完成)
 * @param  无
 * @return 无
 */
static void camera_dcmi_callback_func(void)
{
	lcdmcu_refinsh_show();
	if(camera_show_status == 1)
	{
		camera_dma_stop();
		camera_dcmi_stop();
		camera_show_status = 2;
	}
}

#if 1
/*
 * @brief  拍照(会把图像旋转180度保存)
 * @param  pname：保存图片的文件名
 * @return 状态
 */
uint8_t camera_photo_bmp(char *pname)
{
	uint8_t res, ret;
	uint16_t *temp_buff;
	uint32_t bw, h; 
	
	/*!< 分配内存 >!*/
	FIL *f_jpg = (FIL *)mymalloc(sizeof(FIL));  
	temp_buff = (uint16_t *)mymalloc(Camera_Height * 2); 
	if(f_jpg == NULL || temp_buff == NULL)
	{
		printf("[error] cmaera_photo 申请内存失败\n");
		goto over;
	}

	/*!< 退出显示模式 >!*/
	camera_show_exit();

	/*!< 打开SD卡 >!*/
	res = f_open(f_jpg, (const TCHAR *)pname, FA_WRITE | FA_CREATE_NEW);   // FA_CREATE_NEW存在失败 不存在打开
	if(res != FR_OK)
	{
		printf("[error] cmaera_photo 打开文件失败\n");
		ret = Return_uERR;
		goto  over;
	}
	
	/*!< 写入SD卡 >!*/
	bmp_setHeader((Bitmap_Header*)temp_buff, Camera_Height, Camera_Width);
	f_write(f_jpg, temp_buff, sizeof(Bitmap_Header), (UINT *)&bw); 
	h = Camera_Width;
	for(;;)
	{
		h--;
		for(int w = 0; w < Camera_Height; w++)
		{
			temp_buff[w] = camera_buff_ptr[Camera_Width * (Camera_Height - w -1) + h];
		}
		res = f_write(f_jpg, temp_buff, Camera_Height * 2, (UINT *)&bw); 
		if(res != FR_OK)
		{
			printf("[error] cmaera_photo 写入文件失败\n");
			ret = Return_uERR;
			goto  over;
		}
		if(h <= 0)break;
	}
	ret = Return_uOK;
	printf("[info] 拍照成功\n%s\n", pname);
	
	
over:	
	f_close(f_jpg);
	myfree(f_jpg);
	myfree(temp_buff);
	camera_show_init();                  
	camera_show_start();
	return ret;
}

#else
/*
 * @brief  拍照(会把图像旋转180度保存)
 * @param  pname：保存图片的文件名
 * @return 状态
 */
uint8_t camera_photo_bmp(char *pname)
{
	uint8_t res, ret;
	uint8_t *temp_buff, *pbuf;
	uint32_t bw, i; 
	
	/*!< 分配内存 >!*/
	FIL *f_jpg = (FIL *)mymalloc( sizeof(FIL));  
	temp_buff = (uint8_t *)mymalloc( Camera_Width * 2); 
	if(f_jpg == NULL || temp_buff == NULL)
	{
		printf("[error] cmaera_photo 申请内存失败\n");
		goto over;
	}

	/*!< 退出显示模式 >!*/
	camera_show_exit();

	/*!< 写入SD卡 >!*/
	res = f_open(f_jpg, (const TCHAR *)pname, FA_WRITE | FA_CREATE_NEW);   // FA_CREATE_NEW存在失败 不存在打开
	if(res != FR_OK)
	{
		printf("[error] cmaera_photo 打开文件失败\n");
		ret = Return_uERR;
		goto  over;
	}
	bmp_setHeader((Bitmap_Header*)temp_buff, Camera_Width, Camera_Height);
	f_write(f_jpg, temp_buff, sizeof(Bitmap_Header), (UINT *)&bw); 
	pbuf = (uint8_t*)(camera_buff_ptr);
	i= Camera_Height;
	for(;;)
	{
		i--;
		my_mem_copy(temp_buff, pbuf + Camera_Width * i * 2, Camera_Width * 2);
		res = f_write(f_jpg, temp_buff, Camera_Width * 2, (UINT *)&bw); 
		if(res != FR_OK)
		{
			printf("[error] cmaera_photo 写入文件失败\n");
			ret = Return_uERR;
			goto  over;
		}
		if(i <= 0)break;
	}
	ret = Return_uOK;
	printf("[info] 拍照成功\n%s\n", pname);
	
	
over:	
	f_close(f_jpg);
	myfree( f_jpg);
	myfree( temp_buff);
	camera_show_init();                  
	camera_show_start();
	return ret;
}
#endif





/**
 * @brief       文件名自增（避免覆盖）
 * @note        bmp组合成: 形如 "0:PHOTO/PIC13141.bmp" 的文件名
 *              jpg组合成: 形如 "0:PHOTO/PIC13141.jpg" 的文件名
 * @param       pname : 有效的文件名
 * @param       mode  : 0, 创建.bmp文件;  1, 创建.jpg文件;
 * @retval      无
 */
void camera_new_pathname(char *pname, uint8_t mode)
{
	uint32_t index1;
	uint8_t res;
    FIL *f_jpg = (FIL *)mymalloc( sizeof(FIL));    
	if(f_jpg == NULL)
	{
		printf("[error] camera_new_pathname 分配内存失败\n");
		myfree(f_jpg);
		return;
	}
	
	memset(pname, '\0', 256);
    while (1)
    {
		index1 = rng_get_random_range(100000000, 999999999);
		
        if (mode == 0)  
            sprintf((char *)pname, "0:/PHOTO/%09d.bmp", index1);
        else
            sprintf((char *)pname, "0:/PHOTO/%09d.jpg", index1);
			
		res = f_open(f_jpg, (const TCHAR *)pname, FA_READ);
		if (res == FR_NO_FILE) break;
    }
	
	f_close(f_jpg);
	myfree(f_jpg);
}


