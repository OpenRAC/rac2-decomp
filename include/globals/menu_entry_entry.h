#ifndef GLOBALS_MENU_ENTRY_ENTRY_H
#define GLOBALS_MENU_ENTRY_ENTRY_H
#include "common.h"

/* One entry of g_menu_l00_entry_table: InitEntry12 kind callback id. */
typedef struct MenuEntryEntry {
    /* 0x000 */ u16 unk_000;
    /* 0x002 */ u16 kind;
    /* 0x004 */ void *callback;
    /* 0x008 */ u16 unk_008;
    /* 0x00A */ u16 unk_00A;
} MenuEntryEntry;

#endif
