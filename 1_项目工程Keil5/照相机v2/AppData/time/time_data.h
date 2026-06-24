#ifndef __TIME_DATA_H
#define __TIME_DATA_H


#include "sys.h"

typedef  struct
{
	uint8_t year;
	uint8_t month;
	uint8_t date;
	uint8_t week;
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
	char data_str[64];
	char time_str[64];
}TimeData_t;
extern TimeData_t TimeData;

#endif
