#ifndef GLOBALS_MENU_ACTIVE_ENTRY_H
#define GLOBALS_MENU_ACTIVE_ENTRY_H
#include "common.h"

/* One entry of g_menu_active_entries: entry array pointer. */
typedef struct MenuActiveEntry {
    /* 0x000 */ s16 unk_000;
    /* 0x002 */ u8 pad_002[0xE];
    /* 0x010 */ u16 flags;
    /* 0x012 */ s16 base;
    /* 0x014 */ s16 names[8];
    /* 0x024 */ s16 kind;
    /* 0x026 */ s16 index;
} MenuActiveEntry;

#endif
