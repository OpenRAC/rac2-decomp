#ifndef GLOBALS_RAIL_ENTRY_H
#define GLOBALS_RAIL_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_rail_table: rail entries array. */
typedef struct RailEntry {
    /* 0x000 */ Vec4 head;
    /* 0x010 */ char *path;
    /* 0x014 */ s32 mode;
    /* 0x018 */ u8 pad_018[0x8];
} RailEntry;

#endif
