#ifndef GLOBALS_SAVE_SLOT_ROWS_H
#define GLOBALS_SAVE_SLOT_ROWS_H
#include "common.h"

/* One entry of g_save_slot_rows: SaveRow records. */
typedef struct SaveSlotRows {
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 score;
    /* 0x008 */ s32 extra;
    /* 0x00C */ s32 ticks;
    /* 0x010 */ u8 pad_010[0x4];
    /* 0x014 */ u8 date[4];
    /* 0x018 */ s32 unk_018;
} SaveSlotRows;

#endif
