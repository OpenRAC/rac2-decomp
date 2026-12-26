#ifndef GLOBALS_PATH_ENTRY_ENTRY_H
#define GLOBALS_PATH_ENTRY_ENTRY_H
#include "common.h"

/* One entry of g_path_l03_entry_table: path entry pointers by index. */
typedef struct PathEntryEntry {
    /* 0x000 */ u32 point_count;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ u8 points[1];
    /* 0x011 */ u8 pad_011[0x3];
} PathEntryEntry;

#endif
