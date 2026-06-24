#include "file_data.h"




file_data_t FileData;

void file_data_init(void)
{


	sprintf(FileData.CurrentDir, "0:");
	file_info_init(&FileData.fileInfos);
	file_info_dir_scan(&FileData.fileInfos, FileData.CurrentDir);

}





