#ifndef FILE_NAME_H
#define FILE_NAME_H

#include "file_yang_data.h" 
#include "file_parser.h"

int populate_yang_file_info_from_name(const char* full_file_path, const ProgramOptions* options, YangFileInfo* yang_info);

#endif