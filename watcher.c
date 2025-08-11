#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/stat.h>
#include <time.h>

#include "watcher.h"
#include "state_table.h"
#include "end_tag_check.h"

void watcher_run(const char *folder_path, int interval_sec) {
    while (1) {
        watcher_scan_folder(folder_path);
        state_table_save(".");
        sleep(interval_sec);
    }
}

void watcher_scan_folder(const char *folder_path) {
    static int iteration = 0;
    iteration++;

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);

    printf("\n[Scan %d] %s - Scanning folder: %s\n", iteration, timestamp, folder_path);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    struct dirent *entry;
    DIR *dp = opendir(folder_path);
    if (!dp) {
        perror("opendir");
        return;
    }

    char fullpath[PATH_MAX];
    int total_files = 0;
    int completed_files = 0;
    int incomplete_files = 0;

    while ((entry = readdir(dp)) != NULL) {
        snprintf(fullpath, sizeof(fullpath), "%s/%s", folder_path, entry->d_name);

        struct stat st;
        if (stat(fullpath, &st) != 0 || !S_ISREG(st.st_mode)) continue;

        if (!strstr(entry->d_name, ".xml")) continue;

        total_files++;

        if (state_table_contains(entry->d_name)) continue;

        state_table_add(entry->d_name);

        if (check_end_tag(fullpath)) {
            state_table_mark_processed(entry->d_name);
            printf("File completed: %s\n", entry->d_name);
            completed_files++;
        } else {
            printf("File incomplete: %s\n", entry->d_name);
            incomplete_files++;
        }
    }

    closedir(dp);

    // --- Stop timer and calculate elapsed ---
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed_ms = (end.tv_sec - start.tv_sec) * 1000.0 +
                        (end.tv_nsec - start.tv_nsec) / 1e6;

    // --- Summary ---
    printf("[Scan %d Summary] Total XML files: %d, Completed: %d, Incomplete: %d\n",
           iteration, total_files, completed_files, incomplete_files);
    printf("[Scan %d Timing ] Duration: %.2f ms\n", iteration, elapsed_ms);
}

