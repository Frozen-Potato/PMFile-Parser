#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "args.h"

#define DEFAULT_INTERVAL 60

void parse_args(int argc, char *argv[], ProgramOptions *opts) {
    int opt;
    opts->watchedFolder = NULL;
    opts->outputFile = NULL;
    opts->pollingInterval = DEFAULT_INTERVAL;
    opts->cleanUpAction = false;
    opts->showHelp = false;

    while ((opt = getopt(argc, argv, "hcw:o:t:")) != -1) {
        switch (opt) {
            case 'c':
                opts->cleanUpAction = true;
                break;
            case 'h':
                opts->showHelp = true;
                break;
            case 'w':
                opts->watchedFolder = optarg;
                break;
            case 'o':
                opts->outputFile = optarg;
                break;
            case 't': {
                char *end;
                long interval = strtol(optarg, &end, 10);
                if (end == optarg || *end != '\0' || interval <= 0) {
                    fprintf(stderr, "Invalid interval %s\n", optarg);
                    exit(1);
                }
                opts->pollingInterval = (int)interval;
                break;
            }
            default:
                opts->showHelp = true;
                break;
        }
    }

    if (!opts->watchedFolder && !opts->cleanUpAction) {
        fprintf(stderr, "Error: watch folder (-w) is required unless -c is set.\n");
        opts->showHelp = true;
    }
}

void show_usage() {
    printf("Usage: my_program [options]\n");
    printf("Options:\n");
    printf("  -h, --help\t\tShow this help message and exit\n");
    printf("  -w, --watched_folder <folder>\tSpecify the folder to watch (required)\n");
    printf("  -t, --interval <seconds>\tSet the polling interval in seconds (overridden by -d)\n");
    printf("  -o, --output file\tSpecify an output file (optional)\n");
    printf("  -c, --cleanup\t\tPerform clean-up (will ignore all other arguments)\n");
    printf("\nExamples:\n");
    printf("  my_program -w /path/to/folder -t 120 -o output.txt\n");
    printf("  my_program -w /path/to/folder -c\n");
}
