#ifndef GLOBALS_GORN_SLOT_ENTRY_H
#define GLOBALS_GORN_SLOT_ENTRY_H
#include "common.h"

/* One entry of g_gorn_slot_table: slots array. */
typedef struct GornSlotEntry {
    /* 0x000 */ u8 pad_000[0x40];
    /* 0x040 */ s32 active;
    /* 0x044 */ u8 pad_044[0x1C];
} GornSlotEntry;

#endif
