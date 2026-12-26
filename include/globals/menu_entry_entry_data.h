#ifndef GLOBALS_MENU_ENTRY_ENTRY_DATA_H
#define GLOBALS_MENU_ENTRY_ENTRY_DATA_H
#include "common.h"

/* One entry of g_menu_l04_entry_list: menu build entries. */
typedef struct MenuEntryEntryData {
    /* 0x000 */ u16 unk_000;
    /* 0x002 */ u16 kind;
    /* 0x004 */ void *callback;
    /* 0x008 */ u16 unk_008;
    /* 0x00A */ u16 unk_00A;
} MenuEntryEntryData;

#endif
