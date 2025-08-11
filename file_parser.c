// file_parser.c
#include "file_parser.h"
#include <string.h>
#include <stdio.h> // For debugging, can be removed

FileMoiInfo parse_pm_filename(const char* filename) {
    FileMoiInfo info = {0}; // Initialize all fields to 0

    if (!filename) {
        return info; // Return empty struct on NULL input
    }

    strncpy(info.file_id, filename, sizeof(info.file_id) - 1);
    info.file_id[sizeof(info.file_id) - 1] = '\0';

    if (strlen(filename) < 18) { // Absolute minimum plausible length
        // Not enough characters for even the basic mandatory parts
        fprintf(stderr, "Filename too short: %s\n", filename);
        return info;
    }

    const char* p = filename;

    // Type field (1 character: A, B, C, or D)
    info.type = *p++;
    if (info.type != 'A' && info.type != 'B' && info.type != 'C' && info.type != 'D') {
        fprintf(stderr, "Invalid type character '%c' in filename: %s\n", info.type, filename);
        return info; // Invalid type
    }

    // --- Start Date (YYYYMMDD - 8 characters) ---
    if (p[8] != '.') {
        fprintf(stderr, "Expected '.' after start date in filename: %s\n", filename);
        return info;
    }
    strncpy(info.start_date, p, 8);
    info.start_date[8] = '\0';
    p += 9; // Skip date and dot

    // --- Start Time and Timezone (HHMMshhmm - 9 characters) ---
    if (strlen(p) < 9) {
        fprintf(stderr, "Not enough characters for start time/zone in filename: %s\n", filename);
        return info;
    }
    strncpy(info.start_time, p, 4);
    info.start_time[4] = '\0';
    info.start_tz_sign = p[4];
    if (info.start_tz_sign != '+' && info.start_tz_sign != '-') {
        fprintf(stderr, "Invalid start timezone sign '%c' in filename: %s\n", info.start_tz_sign, filename);
        return info;
    }
    strncpy(info.start_tz_hour, p + 5, 2);
    info.start_tz_hour[2] = '\0';
    strncpy(info.start_tz_min, p + 7, 2);
    info.start_tz_min[2] = '\0';
    p += 9;

    // --- Separator before End Time ---
    if (*p != '-') {
        fprintf(stderr, "Expected '-' separator before end time in filename: %s\n", filename);
        return info;
    }
    p++;

    // --- Handle End Date for types C and D ---
    if (info.type == 'C' || info.type == 'D') {
        // End date should be present (YYYYMMDD)
        if (strlen(p) < 10 || p[8] != '.') { // Need at least date + dot + time
            fprintf(stderr, "Missing or malformed end date for type %c in filename: %s\n", info.type, filename);
            return info;
        }
        strncpy(info.end_date, p, 8);
        info.end_date[8] = '\0';
        p += 9; // Skip date and dot
    }

    // --- End Time and Timezone (HHMMshhmm - 9 characters) ---
    if (strlen(p) < 9) {
        fprintf(stderr, "Not enough characters for end time/zone in filename: %s\n", filename);
        return info;
    }
    strncpy(info.end_time, p, 4);
    info.end_time[4] = '\0';
    info.end_tz_sign = p[4];
    if (info.end_tz_sign != '+' && info.end_tz_sign != '-') {
        fprintf(stderr, "Invalid end timezone sign '%c' in filename: %s\n", info.end_tz_sign, filename);
        return info;
    }
    strncpy(info.end_tz_hour, p + 5, 2);
    info.end_tz_hour[2] = '\0';
    strncpy(info.end_tz_min, p + 7, 2);
    info.end_tz_min[2] = '\0';
    p += 9;

    // --- Parse optional fields: jobIdList, UniqueIdList, RC ---
    while (*p) {
        if (strncmp(p, "_-", 2) == 0) {
            // Check if it's the _-_<RC> pattern or just _-<jobIdList>
            if (strncmp(p, "_-_", 3) == 0) {
                // This is the RC field: _-_<RC>
                p += 3;
                char* dest = info.rc;
                size_t len = 0;
                while (*p && len < sizeof(info.rc) - 1) {
                    *dest++ = *p++;
                    len++;
                }
                *dest = '\0';
                // RC is typically the last field, so we can break
                break;
            } else {
                // This is the jobIdList: _-<jobIdList>
                p += 2;
                char* dest = info.job_ids;
                size_t len = 0;
                while (*p && *p != '_' && len < sizeof(info.job_ids) - 1) {
                    *dest++ = *p++;
                    len++;
                }
                *dest = '\0';
                // Continue parsing, there might be more fields
            }
        } else if (*p == '_') {
            // This is the UniqueIdList: _<UniqueIdList>
            // But make sure it's not the start of _- or _-_
            if (strncmp(p, "_-", 2) != 0) {
                p++; // Skip the '_'
                char* dest = info.unique_ids;
                size_t len = 0;
                // Stop at the next _-_ pattern or end of string
                while (*p && strncmp(p, ".xml", 4) != 0 && len < sizeof(info.rc) - 1) {
                    *dest++ = *p++;
                    len++;
                }
                *dest = '\0';
                // Continue parsing
            } else {
                // This case is already handled above, but just in case
                p++; // Move forward if we somehow land here
            }
        } else {
            // Unknown or unexpected character, skip it
            fprintf(stderr, "Unexpected character '%c' while parsing optional fields in filename: %s\n", *p, filename);
            p++;
        }
    }

    return info; // Return the successfully parsed struct
}

void print_file_moi_info(const FileMoiInfo* info) {
    if (!info) return;

    printf("---- FileMoiInfo Debug ----\n");
    printf("  File ID        : %s\n", info->file_id);
    printf("  Type           : %c\n", info->type);
    printf("  Start Date     : %s\n", info->start_date);
    printf("  Start Time     : %s\n", info->start_time);
    printf("  Start TZ       : %c%s:%s\n", info->start_tz_sign, info->start_tz_hour, info->start_tz_min);
    printf("  End Date       : %s\n", info->end_date);
    printf("  End Time       : %s\n", info->end_time);
    printf("  End TZ         : %c%s:%s\n", info->end_tz_sign, info->end_tz_hour, info->end_tz_min);
    printf("  Job IDs        : %s\n", info->job_ids);
    printf("  Unique IDs     : %s\n", info->unique_ids);
    printf("  RC             : %s\n", info->rc);
    printf("---------------------------\n");
}