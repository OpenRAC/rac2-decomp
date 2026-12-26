#ifndef GLOBALS_LEVEL_TEXT_ENTRY_H
#define GLOBALS_LEVEL_TEXT_ENTRY_H
#include "common.h"

/* One entry of g_level_text_table: Text entries offset fixed. */
typedef struct LevelTextEntry {
    /* 0x000 */ s32 offset;
    /* 0x004 */ u8 pad_004[0xC];
} LevelTextEntry;

#endif
