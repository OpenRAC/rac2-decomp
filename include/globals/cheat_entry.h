#ifndef GLOBALS_CHEAT_ENTRY_H
#define GLOBALS_CHEAT_ENTRY_H
#include "common.h"

/* One entry of g_cheat_list: built unlocked cheat list. */
typedef struct CheatEntry {
    /* 0x000 */ s32 name_text;
    /* 0x004 */ s32 value;
    /* 0x008 */ s32 on_text;
    /* 0x00C */ s32 off_text;
    /* 0x010 */ s32 unk_010;
} CheatEntry;

#endif
