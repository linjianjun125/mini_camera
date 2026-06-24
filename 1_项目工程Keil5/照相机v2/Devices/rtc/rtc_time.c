#include "rtc.h"
#include "../../system/debug.h"
#include "../../system/delay.h"



/* 
 * @brief  获取时间(时分秒)
 * @param  无
 * @return 无
 */
void rtc_get_time(uint8_t *hour, uint8_t *min, uint8_t *sec, uint8_t *ampm)
{
    uint32_t temp = 0;

    while (rtc_wait_synchro());

    temp = RTC->TR;
    *hour = rtc_bcd2dec((temp >> 16) & 0X3F);
    *min = rtc_bcd2dec((temp >> 8) & 0X7F);
    *sec = rtc_bcd2dec(temp & 0X7F);
    *ampm = temp >> 22;
}


/* 
 * @brief  获取时间(年月日)
 * @param  无
 * @return 无
 */
void rtc_get_date(uint8_t *year, uint8_t *month, uint8_t *date, uint8_t *week)
{
    uint32_t temp = 0;

    while (rtc_wait_synchro());

    temp = RTC->DR;
    *year = rtc_bcd2dec((temp >> 16) & 0XFF);
    *month = rtc_bcd2dec((temp >> 8) & 0X1F);
    *date = rtc_bcd2dec(temp & 0X3F);
    *week = (temp >> 13) & 0X07;
}

/* 
 * @brief  设置时间(时分秒)
 * @param  无
 * @return 无
 */
uint8_t rtc_set_time(uint8_t hour, uint8_t min, uint8_t sec, uint8_t ampm)
{
    uint32_t temp = 0;

    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;
    if (rtc_init_mode())
        return 1;

    temp = (((uint32_t)ampm & 0X01) << 22) | ((uint32_t)rtc_dec2bcd(hour) << 16) |
			((uint32_t)rtc_dec2bcd(min) << 8) | (rtc_dec2bcd(sec));
    RTC->TR = temp;
    RTC->ISR &= ~(1 << 7);
    return 0;
}

/* 
 * @brief  设置时间(年月日)
 * @param  无
 * @return 无
 */
uint8_t rtc_set_date(uint8_t year, uint8_t month, uint8_t date, uint8_t week)
{
    uint32_t temp = 0;

    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;
    if (rtc_init_mode())
        return 1;

    temp = (((uint32_t)week & 0X07) << 13) | ((uint32_t)rtc_dec2bcd(year) << 16) |
           ((uint32_t)rtc_dec2bcd(month) << 8) | (rtc_dec2bcd(date));

    RTC->DR = temp;
    RTC->ISR &= ~(1 << 7);

    return 0;
}


