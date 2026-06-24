#include "camera_sccb.h"
#include "delay.h"


void camera_sccb_init(void)
{
    CAMERA_SCCB_ENABLE();

    config_gpio_init(CAMERA_SCCB_SCL_GPIO, CAMERA_SCCB_SCL_PIN,  ConfigIO_Mode_OUT, ConfigIO_Omode_OD, ConfigIO_Speed_MID, ConfigIO_Pupd_PU);
    config_gpio_init(CAMERA_SCCB_SDA_GPIO, CAMERA_SCCB_SDA_PIN,  ConfigIO_Mode_OUT, ConfigIO_Omode_OD, ConfigIO_Speed_MID, ConfigIO_Pupd_PU);

    sccb_stop();
}


/**
 * @brief   OV5640 读寄存器
 * @param   reg : 寄存器地址
 * @retval  读到的寄存器值
 */
uint8_t ov5640_read_reg(uint16_t reg)
{
    uint8_t data = 0;
    sccb_start();                /* 启动SCCB传输 */
    sccb_send_byte(OV5640_ADDR); /* 写器件ID */
    sccb_send_byte(reg >> 8);    /* 写寄存器高8位地址 */
    sccb_send_byte(reg);         /* 写寄存器低8位地址 */
    sccb_stop();

    /* 设置寄存器地址后，才是读 */
    sccb_start();
    sccb_send_byte(OV5640_ADDR | 0X01); /* 发送读命令 */
    data = sccb_read_byte();            /* 读取数据 */
    sccb_nack();
    sccb_stop();
    return data;
}

/**
 * @brief       OV5640 写寄存器
 * @param       reg : 寄存器地址
 * @param       data: 要写入寄存器的值
 * @retval      0, 成功; 1, 失败;
 */
uint8_t ov5640_write_reg(uint16_t reg, uint8_t data)
{
    uint8_t res = 0;
    sccb_start(); /* 启动SCCB传输 */

    if (sccb_send_byte(OV5640_ADDR))
        res = 1; /* 写器件ID */

    if (sccb_send_byte(reg >> 8))
        res = 1; /* 写寄存器高8位地址 */

    if (sccb_send_byte(reg))
        res = 1; /* 写寄存器低8位地址 */

    if (sccb_send_byte(data))
        res = 1; /* 写数据 */

    sccb_stop();
    return res;
}










static void camera_sccb_delay(void)
{
    sys_delay_us(5);
}

/**
 * @brief       产生SCCB起始信号
 * @param       无
 * @retval      无
 */
void sccb_start(void)
{
    camera_sccb_sda_write(1);
    camera_sccb_scl_write(1);
    camera_sccb_delay();
    camera_sccb_sda_write(0);    /* START信号: 当SCL为高时, SDA从高变成低, 表示起始信号 */
    camera_sccb_delay();
    camera_sccb_scl_write(0);    /* 钳住SCCB总线，准备发送或接收数据 */
    camera_sccb_delay();
}

/**
 * @brief       产生SCCB停止信号
 * @param       无
 * @retval      无
 */
void sccb_stop(void)
{
    camera_sccb_sda_write(0);    /* STOP信号: 当SCL为高时, SDA从低变成高, 表示停止信号 */
    camera_sccb_delay();
    camera_sccb_scl_write(1);
    camera_sccb_delay();
    camera_sccb_sda_write(1);    /* 发送SCCB总线结束信号 */
    camera_sccb_delay();
}

/**
 * @brief       不产生ACK应答
 * @param       无
 * @retval      无
 */
void sccb_nack(void)
{
    camera_sccb_sda_write(1);    /* SCL 0 -> 1  时 SDA = 1,表示不应答 */
    camera_sccb_delay();
    camera_sccb_scl_write(1);    /* 产生一个时钟 */
    camera_sccb_delay();
    camera_sccb_scl_write(0);
    camera_sccb_delay();
}

/**
 * @brief       SCCB 发送一个字节
 * @param       data: 要发送的数据
 * @retval      无
 */
uint8_t sccb_send_byte(uint8_t data)
{
    uint8_t t, res;
    
    for (t = 0; t < 8; t++)
    {
        camera_sccb_sda_write((data & 0x80) >> 7);   /* 高位先发送 */
        camera_sccb_delay();
        camera_sccb_scl_write(1);
        camera_sccb_delay();
        camera_sccb_scl_write(0);
        data <<= 1;     /* 左移1位,用于下一次发送 */
    }
    camera_sccb_sda_write(1);        /* 发送完成, 主机释放SDA线 */
    camera_sccb_delay();
    camera_sccb_scl_write(1);        /* 接收第九位,以判断是否发送成功 */
    camera_sccb_delay();

    if (camera_sccb_sda_read())
    {
        res = 1;        /* SDA=1发送失败，返回1 */
    }
    else 
    {
        res = 0;        /* SDA=0发送成功，返回0 */
    } 

    camera_sccb_scl_write(0);
    return res;
}

/**
 * @brief       SCCB 读取一个字节
 * @param       无
 * @retval      读取到的数据
 */
uint8_t sccb_read_byte(void)
{
    uint8_t i, receive = 0;

    for (i = 0; i < 8; i++ )    /* 接收1个字节数据 */
    {
        receive <<= 1;          /* 高位先输出,所以先收到的数据位要左移 */
        camera_sccb_scl_write(1);
        camera_sccb_delay();

        if (camera_sccb_sda_read())
        {
            receive++;
        }
        
        camera_sccb_scl_write(0);
        camera_sccb_delay();
    }
    return receive;
}


















