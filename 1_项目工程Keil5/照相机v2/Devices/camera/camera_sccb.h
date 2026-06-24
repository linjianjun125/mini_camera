#ifndef __CAMERA_SCCB_H
#define __CAMERA_SCCB_H

#include "sys.h"


#define CAMERA_SCCB_ENABLE()            do{ConfigRCC_GPIOB_EN();}while(0)
#define CAMERA_SCCB_SCL_GPIO            GPIOB
#define CAMERA_SCCB_SDA_GPIO            GPIOB
#define CAMERA_SCCB_SCL_PIN             ConfigIO_Pin3
#define CAMERA_SCCB_SDA_PIN             ConfigIO_Pin4

/* IO操作函数 */
#define camera_sccb_scl_write(x)        config_gpio_set(CAMERA_SCCB_SCL_GPIO, CAMERA_SCCB_SCL_PIN, x)     /* SCL */
#define camera_sccb_sda_write(x)        config_gpio_set(CAMERA_SCCB_SDA_GPIO, CAMERA_SCCB_SDA_PIN, x)     /* SDA */
#define camera_sccb_sda_read()          config_gpio_get(CAMERA_SCCB_SDA_GPIO, CAMERA_SCCB_SDA_PIN)         /* 读取SDA */


/* OV5640的IIC地址 */
#define OV5640_ADDR         0X78        


/*!< API >!*/
void camera_sccb_init(void);
uint8_t ov5640_read_reg(uint16_t reg);
uint8_t ov5640_write_reg(uint16_t reg,uint8_t data);


/*!< static API >!*/
void sccb_stop(void);
void sccb_start(void);
void sccb_nack(void);
uint8_t sccb_read_byte(void);
uint8_t sccb_send_byte(uint8_t data);

#endif













