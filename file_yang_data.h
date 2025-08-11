// file_yang_data.h
#ifndef FILE_YANG_DATA_H
#define FILE_YANG_DATA_H

#include <time.h>
#include <stdint.h>
#include "file_parser.h" // For FileMoiInfo

typedef struct {
    // From filename parsing
    FileMoiInfo pm_info; // Your existing struct

    // --- YANG Attributes ---
    // Mandatory ones
    char file_location[512];     // Constructed from filename/path + placeholder URI
    char file_compression[32];   // Placeholder
    uint64_t file_size;          // Placeholder
    char file_data_type[32];     // Inferred from filename context (PERFORMANCE)
    char file_format[128];       // Placeholder for XML schema ID
    char file_ready_time_str[64]; // Placeholder RFC 3339 time string
    char file_expiration_time_str[64]; // Placeholder RFC 3339 time string
    char file_content[1024];     // Placeholder content or note

    // Optional ones
    char job_ref[512];           // Constructed from pm_info.job_ids if available
    char job_id[256];            // Copied from pm_info.job_ids

    // Status flag
    int is_parsed_ok;            // Was filename parsing successful?

} YangFileInfo;

#endif // FILE_YANG_DATA_H