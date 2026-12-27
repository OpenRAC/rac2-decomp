#ifndef GLOBALS_SLOT_ENTRY_H
#define GLOBALS_SLOT_ENTRY_H
#include "common.h"

/* One entry of g_level_sounds_l00: Slot32 array. */
typedef struct SlotEntry {
    /* 0x000 */ u8 pad_000[0x1A];
    /* 0x01A */ s16 h1_a;
    /* 0x01C */ s32 i1_c;
} SlotEntry;

#endif
