#ifndef __CAMERA_OV5640_H
#define __CAMERA_OV5640_H

#include "sys.h"
#include "sys.h"


#define OV5640_GPIO_ENABLE()			do{ConfigRCC_GPIOA_EN();ConfigRCC_GPIOD_EN();}while(0)
#define OV5640_RESET_GPIO              	GPIOA
#define OV5640_PWDN_GPIO              	GPIOD
#define OV5640_RESET_PIN               	ConfigIO_Pin15
#define OV5640_PWDN_PIN               	ConfigIO_Pin6


#define ov5640_reset_write(x)       	config_gpio_set(OV5640_RESET_GPIO, OV5640_RESET_PIN, x)  
#define ov5640_pwdm_write(x)       		config_gpio_set(OV5640_PWDN_GPIO, OV5640_PWDN_PIN, x) 

/* OV5640的ID和访问地址 */
#define OV5640_ID           0X5640      /* OV5640的芯片ID */
#define OV5640_CHIPIDH      0X300A      /* OV5640芯片ID高字节 */
#define OV5640_CHIPIDL      0X300B      /* OV5640芯片ID低字节 */
 

/* 对外接口函数 */
uint8_t ov5640_init(void);  

 void ov5640_open(void);
 void ov5640_close(void);
void ov5640_mode_select(uint8_t mode);
void ov5640_jpeg_mode(void);
void ov5640_rgb565_mode(void);
void ov5640_flash_ctrl(uint8_t sw);

void ov5640_sharpness(uint8_t sharp);
void ov5640_brightness(uint8_t bright);
void ov5640_contrast(uint8_t contrast);
void ov5640_exposure(uint8_t exposure);
void ov5640_light_mode(uint8_t mode);
void ov5640_special_effects(uint8_t eft);
void ov5640_color_saturation(uint8_t sat);
void ov5640_test_pattern(uint8_t mode);


uint8_t ov5640_outsize_set(uint16_t offx,uint16_t offy,uint16_t width,uint16_t height);
uint8_t ov5640_image_window_set(uint16_t offx,uint16_t offy,uint16_t width,uint16_t height); 


uint8_t ov5640_focus_init(void);
uint8_t ov5640_focus_single(void);
uint8_t ov5640_focus_constant(void);

#endif





















