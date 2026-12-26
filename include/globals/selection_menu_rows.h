#ifndef GLOBALS_SELECTION_MENU_ROWS_H
#define GLOBALS_SELECTION_MENU_ROWS_H
#include "common.h"

/* One entry of g_selection_menu_rows: index per row. */
typedef struct SelectionMenuRows {
    /* 0x000 */ u8 pad_000[0x6];
    /* 0x006 */ s16 index;
    /* 0x008 */ u8 pad_008[0x2];
} SelectionMenuRows;

#endif
