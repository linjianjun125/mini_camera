#ifndef __FILE_DATA_H
#define __FILE_DATA_H


#include "file_info.h"


typedef struct
{
	char CurrentDir[256];
	fileInfos_t fileInfos;
}file_data_t;
extern file_data_t FileData;

void file_data_init(void);

#endif


