#ifndef GLOBALS_TRIGGER_ACTIVE_TABLE_H
#define GLOBALS_TRIGGER_ACTIVE_TABLE_H
#include "common.h"

/* The record of g_marker_slot_table, g_trigger_active_table: flags per id. */
typedef struct TriggerActiveTable {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ u8 entries[1];
} TriggerActiveTable;

#endif
