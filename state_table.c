#include "state_table.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <limits.h>

#define TABLE_SIZE 32768

typedef struct FileEntry {
    char *filename;
    bool processed;
    struct FileEntry *next;
} FileEntry;

static FileEntry *table[TABLE_SIZE];

static unsigned int hash(const char *str) {
    unsigned int h = 5381;
    int c;
    while ((c = *str++))
        h = ((h << 5) + h) + c;
    return h % TABLE_SIZE;
}

void state_table_init() {
    memset(table, 0, sizeof(table));
}

void state_table_free() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        FileEntry *cur = table[i];
        while (cur) {
            FileEntry *tmp = cur;
            cur = cur->next;
            free(tmp->filename);
            free(tmp);
        }
    }
}

bool state_table_contains(const char *filename) {
    unsigned int index = hash(filename);
    FileEntry *cur = table[index];
    while (cur) {
        if (strcmp(cur->filename, filename) == 0)
            return true;
        cur = cur->next;
    }
    return false;
}

void state_table_add(const char *filename) {
    if (state_table_contains(filename)) return;

    unsigned int index = hash(filename);
    FileEntry *entry = malloc(sizeof(FileEntry));
    if (!entry) return;

    entry->filename = malloc(strlen(filename) + 1);
    if (!entry->filename) {
        free(entry);
        return;
    }
    strcpy(entry->filename, filename);

    entry->processed = false;
    entry->next = table[index];
    table[index] = entry;
}


void state_table_mark_processed(const char *filename) {
    unsigned int index = hash(filename);
    FileEntry *cur = table[index];
    while (cur) {
        if (strcmp(cur->filename, filename) == 0) {
            cur->processed = true;
            return;
        }
        cur = cur->next;
    }
}

bool state_table_is_processed(const char *filename) {
    unsigned int index = hash(filename);
    FileEntry *cur = table[index];
    while (cur) {
        if (strcmp(cur->filename, filename) == 0)
            return cur->processed;
        cur = cur->next;
    }
    return false;
}

void state_table_save(const char *folder) {
    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/.monitor_state.dat", folder);
    FILE *f = fopen(path, "wb");
    if (!f) return;

    for (int i = 0; i < TABLE_SIZE; ++i) {
        FileEntry *cur = table[i];
        while (cur) {
            size_t len = strlen(cur->filename);
            fwrite(&len, sizeof(len), 1, f);
            fwrite(cur->filename, 1, len, f);
            fwrite(&cur->processed, sizeof(bool), 1, f);
            cur = cur->next;
        }
    }

    fclose(f);
}

void state_table_load(const char *folder) {
    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/.monitor_state.dat", folder);
    FILE *f = fopen(path, "rb");
    if (!f) return;

    while (1) {
        size_t len;
        if (fread(&len, sizeof(len), 1, f) != 1) break;

        char *name = malloc(len + 1);
        if (!name || fread(name, 1, len, f) != len) {
            free(name);
            break;
        }
        name[len] = '\0';

        bool processed;
        if (fread(&processed, sizeof(bool), 1, f) != 1) {
            free(name);
            break;
        }

        unsigned int index = hash(name);
        FileEntry *entry = malloc(sizeof(FileEntry));
        entry->filename = name;
        entry->processed = processed;
        entry->next = table[index];
        table[index] = entry;
    }

    fclose(f);
}
