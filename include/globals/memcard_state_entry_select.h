#ifndef GLOBALS_MEMCARD_STATE_ENTRY_SELECT_H
#define GLOBALS_MEMCARD_STATE_ENTRY_SELECT_H
#include "common.h"

/* The record of g_memcard_state_entry_select. */
typedef struct MemcardStateEntrySelect {
    /* 0x000 */ u8 unk_000[348];
    /* 0x15C */ s32 mode_15c;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 selected_164;
    /* 0x168 */ s32 unk_168;
} MemcardStateEntrySelect;

#endif
