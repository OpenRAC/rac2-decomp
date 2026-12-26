#ifndef GLOBALS_MENU_SOURCE_ENTRY_H
#define GLOBALS_MENU_SOURCE_ENTRY_H
#include "common.h"

/* One entry of g_menu_l00_source_entries: id value source. */
typedef struct MenuSourceEntry {
    /* 0x000 */ u16 unk_000;
    /* 0x002 */ u16 unk_002;
    /* 0x004 */ u16 unk_004;
    /* 0x006 */ s8 rest[6];
} MenuSourceEntry;

#endif
