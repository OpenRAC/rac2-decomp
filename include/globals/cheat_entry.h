#ifndef GLOBALS_CHEAT_ENTRY_H
#define GLOBALS_CHEAT_ENTRY_H
#include "common.h"

/* One entry of g_cheat_list: built unlocked cheat list. */
typedef struct CheatEntry {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s32 unk_00C;
    /* 0x010 */ s32 unk_010;
} CheatEntry;

#endif
