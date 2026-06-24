#ifndef __TIME_TASK_H
#define __TIME_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "../../AppData/user_data.h"

extern TaskHandle_t time_task_Handler;    
void time_task(void *pvParameters);


#endif

