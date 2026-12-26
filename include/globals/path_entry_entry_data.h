#ifndef GLOBALS_PATH_ENTRY_ENTRY_DATA_H
#define GLOBALS_PATH_ENTRY_ENTRY_DATA_H
#include "common.h"

/* One entry of g_path_l05_entry_table: 32-byte entries per object. */
typedef struct PathEntryEntryData {
    /* 0x000 */ u8 pad_000[0x1C];
    /* 0x01C */ char *entry;
} PathEntryEntryData;

#endif
