#ifndef ARGS_H
#define ARGS_H

#include <stdbool.h>

typedef struct {
    char *watchedFolder;
    char *outputFile;
    bool cleanUpAction;
    bool showHelp;
    int pollingInterval;
} ProgramOptions;

void parse_args(int argc, char *argv[], ProgramOptions *opts);
void show_usage();

#endif
