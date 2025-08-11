#ifndef FILE_PARSER_H
#define FILE_PARSER_H

#include <stddef.h> // For size_t

typedef struct {
    char type;                      ///< File type: 'A', 'B', 'C', or 'D'
    char start_date[9];             ///< Start date YYYYMMDD (null-terminated)
    char start_time[5];             ///< Start time HHMM (null-terminated)
    char start_tz_sign;             ///< Start time zone sign: '+' or '-'
    char start_tz_hour[3];          ///< Start time zone hour hh (null-terminated)
    char start_tz_min[3];           ///< Start time zone minute mm (null-terminated)

    char end_date[9];               ///< End date YYYYMMDD (null-terminated, C/D types only)
    char end_time[5];               ///< End time HHMM (null-terminated)
    char end_tz_sign;               ///< End time zone sign: '+' or '-'
    char end_tz_hour[3];            ///< End time zone hour hh (null-terminated)
    char end_tz_min[3];             ///< End time zone minute mm (null-terminated)

    char job_ids[256];              ///< Comma-separated Job IDs (from _-<jobIdList>)
    char unique_ids[256];           ///< Comma-separated Unique IDs/Object DNs (from _<UniqueIdList>)
    char rc[64];                    ///< Reporting Controller identifier (from _-_<RC>)
    char file_id[256];              ///< Full original filename
} FileMoiInfo;

FileMoiInfo parse_pm_filename(const char* filename);
void print_file_moi_info(const FileMoiInfo* info);
#endif