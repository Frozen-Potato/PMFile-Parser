#include "end_tag_check.h"
#include <stdio.h>
#include <string.h>

#define END_TAG "</measDataFile>"
#define READ_TAIL 256

bool check_end_tag(const char *filepath) {
    FILE *f = fopen(filepath, "r");
    if (!f) return false;

    fseek(f, -READ_TAIL, SEEK_END);

    char buf[READ_TAIL + 1] = {0};
    fread(buf, 1, READ_TAIL, f);
    fclose(f);

    return strstr(buf, END_TAG) != NULL;
}
