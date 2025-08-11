#ifndef STATE_TABLE_H
#define STATE_TABLE_H

#include <stdbool.h>

void state_table_init();
void state_table_free();

bool state_table_contains(const char *filename);
void state_table_add(const char *filename);
void state_table_mark_processed(const char *filename);
bool state_table_is_processed(const char *filename);

void state_table_cleanup();
void state_table_save(const char *folder);
void state_table_load(const char *folder);

#endif
