#ifndef __UI_TASK_H
#define __UI_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "../../AppData/user_data.h"


extern TaskHandle_t ui_task_Handler;    
void ui_task(void *pvParameters);


#endif

