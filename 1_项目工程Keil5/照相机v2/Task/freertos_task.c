#include "freertos_task.h"
#include "ui_task.h"
#include "time_task.h"
#include "../../system/debug.h"
#include "../../middle/malloc/malloc.h"
#include "../../devices/rtc/rtc.h"



void freertos_task(void)
{
	user_data_init();
	
    /*!< ui_task >!*/
    xTaskCreate(ui_task,   		"ui_task", 		512, 	NULL, 2, &ui_task_Handler); 
	/*!< time_task >!*/
	xTaskCreate(time_task, 		"time_task", 	64, 	NULL, 1, &time_task_Handler); 

    vTaskStartScheduler();
}










