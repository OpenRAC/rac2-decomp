#ifndef GLOBALS_LEVEL_SLOT_ENTRY_H
#define GLOBALS_LEVEL_SLOT_ENTRY_H
#include "common.h"

/* One entry of g_effect_record_table_2_l00: id callback slots. */
typedef struct LevelSlotEntry {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 key;
    /* 0x008 */ u8 pad_008[0x18];
    /* 0x020 */ u8 body[42000];
} LevelSlotEntry;

#endif
