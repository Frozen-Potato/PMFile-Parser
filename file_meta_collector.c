// file_metadata_collector.c
#include "file_meta_collector.h"
#include "args.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>


static void generate_placeholder_datetime(char* buffer, size_t buffer_size) {
    time_t now = time(NULL);
    struct tm *tm_info = gmtime(&now); 

 
    if (strftime(buffer, buffer_size, "%Y-%m-%dT%H:%M:%SZ", tm_info) == 0) {
        strncpy(buffer, "1970-01-01T00:00:00Z", buffer_size - 1);
    }
    buffer[buffer_size - 1] = '\0'; 
}


static uint64_t generate_placeholder_filesize() {

    return (rand() % (10 * 1024 * 1024 - 1024 + 1)) + 1024;
}



int populate_yang_file_info_from_name(const char* full_file_path, const ProgramOptions* options, YangFileInfo* yang_info) {
    if (!full_file_path || !yang_info) {
        return -1;
    }

    // Initialize the structure
    memset(yang_info, 0, sizeof(YangFileInfo));

    // 1. Parse the filename
    const char* filename = strrchr(full_file_path, '/');
    if (!filename) {
        filename = full_file_path;
    } else {
        filename++; // Move past the '/'
    }

    yang_info->pm_info = parse_pm_filename(filename);
    if (strlen(yang_info->pm_info.file_id) == 0) {
        fprintf(stderr, "Error: Filename parsing failed for %s\n", filename);
        yang_info->is_parsed_ok = 0;
        return -1; // Critical failure if filename parsing fails
    } else {
        yang_info->is_parsed_ok = 1;
        printf("Filename parsed successfully.\n");
    }

    
    if (options && options->outputFile && strlen(options->outputFile) > 0) {
        
        const char* base_uri = options->outputFile;
        size_t base_len = strlen(base_uri);
        if (base_len > 0 && base_uri[base_len - 1] != '/') {
             int written = snprintf(yang_info->file_location, sizeof(yang_info->file_location),
                          "%s/%s", base_uri, filename);
             if (written < 0 || written >= (int)sizeof(yang_info->file_location)) {
                 fprintf(stderr, "Warning: fileLocation URI truncated.\n");
             }
        } else {
             int written = snprintf(yang_info->file_location, sizeof(yang_info->file_location),
                          "%s%s", base_uri, filename);
             if (written < 0 || written >= (int)sizeof(yang_info->file_location)) {
                 fprintf(stderr, "Warning: fileLocation URI truncated.\n");
             }
        }
    } else {
        // Fallback: construct a file:// URI using the full path or just filename
        int written = snprintf(yang_info->file_location, sizeof(yang_info->file_location),
                 "file://%s", full_file_path); // Or just use filename if path is not needed
        if (written < 0 || written >= (int)sizeof(yang_info->file_location)) {
            fprintf(stderr, "Warning: fileLocation URI (fallback) truncated.\n");
        }
    }

    strncpy(yang_info->file_compression, "NONE", sizeof(yang_info->file_compression) - 1);
    yang_info->file_compression[sizeof(yang_info->file_compression) - 1] = '\0';

    yang_info->file_size = generate_placeholder_filesize(); // Random size

     strncpy(yang_info->file_data_type, "PERFORMANCE", sizeof(yang_info->file_data_type) - 1);
    yang_info->file_data_type[sizeof(yang_info->file_data_type) - 1] = '\0';
    strncpy(yang_info->file_format, "3GPP PM XML v1.0", sizeof(yang_info->file_format) - 1);
    yang_info->file_format[sizeof(yang_info->file_format) - 1] = '\0';
    generate_placeholder_datetime(yang_info->file_ready_time_str, sizeof(yang_info->file_ready_time_str));
    time_t future_time = time(NULL) + (7 * 24 * 60 * 60); // + 7 days
    struct tm *tm_future = gmtime(&future_time);
    if (strftime(yang_info->file_expiration_time_str, sizeof(yang_info->file_expiration_time_str),
                 "%Y-%m-%dT%H:%M:%SZ", tm_future) == 0) {
        strncpy(yang_info->file_expiration_time_str, "1970-01-08T00:00:00Z",
                sizeof(yang_info->file_expiration_time_str) - 1);
    }
    yang_info->file_expiration_time_str[sizeof(yang_info->file_expiration_time_str) - 1] = '\0';
    strncpy(yang_info->file_content, "[File content would be retrieved separately or via fileLocation]",
            sizeof(yang_info->file_content) - 1);
    yang_info->file_content[sizeof(yang_info->file_content) - 1] = '\0';

    if (strlen(yang_info->pm_info.job_ids) > 0) {
        snprintf(yang_info->job_ref, sizeof(yang_info->job_ref),
                 "PerfMetricJob=%s", yang_info->pm_info.job_ids);
        yang_info->job_ref[sizeof(yang_info->job_ref) - 1] = '\0';
    } else {
        yang_info->job_ref[0] = '\0'; 
    }


    if (strlen(yang_info->pm_info.job_ids) > 0) {
        strncpy(yang_info->job_id, yang_info->pm_info.job_ids, sizeof(yang_info->job_id) - 1);
        yang_info->job_id[sizeof(yang_info->job_id) - 1] = '\0';
    } else {
        yang_info->job_id[0] = '\0'; 
    }

    printf("populate_yang_file_info_from_name completed for %s\n", full_file_path);
    return 0; // Success
}