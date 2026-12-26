#ifndef GLOBALS_GRID_MENU_CURSOR_CELLS_H
#define GLOBALS_GRID_MENU_CURSOR_CELLS_H
#include "common.h"

/* One entry of g_grid_menu_cursor_cells, g_grid_menu_selection_rows. */
typedef struct GridMenuCursorCells {
    /* 0x000 */ u8 pad_000[0x6];
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ s16 tail;
} GridMenuCursorCells;

#endif
