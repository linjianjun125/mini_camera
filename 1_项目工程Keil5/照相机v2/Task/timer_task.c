#include "time_task.h"
#include "../../system/debug.h"
#include "../../devices/rtc/rtc.h"
#include "../../middle/malloc/malloc.h"
#include "../../AppData/user_data.h"


TaskHandle_t   time_task_Handler;     
void time_task(void *pvParameters)
{
    uint8_t ap = 1;
    
    while(1)
    {
        rtc_get_date(&TimeData.year, &TimeData.month, &TimeData.date, &TimeData.week);
        rtc_get_time(&TimeData.hour, &TimeData.min, &TimeData.sec, &ap);
		memset(TimeData.time_str, '\0', 64);
		memset(TimeData.data_str, '\0', 64);
		sprintf(TimeData.time_str, "%02d:%02d:%02d", TimeData.hour, TimeData.min, TimeData.sec);
		sprintf(TimeData.data_str, "%02d-%02d-%02d", TimeData.year, TimeData.month, TimeData.date);							
        vTaskDelay(100);
    }
}


