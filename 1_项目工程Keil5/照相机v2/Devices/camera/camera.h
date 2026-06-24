#ifndef __CAMERA_H
#define __CAMERA_H


#include "sys.h"
#include "sys.h"
#include "../../AppData/user_data.h"

uint8_t camera_init(void);
void camera_show_init(void);
uint8_t camera_show_start(void);
uint8_t camera_show_exit(void);

uint8_t camera_photo_bmp(char *pname);
//uint8_t camera_photo_bmp(char *pname, int width, int height);
//uint8_t cmaera_photo_jpeg(char *pname, int width, int height);
void camera_new_pathname(char *pname, uint8_t mode);


#endif


