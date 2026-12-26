#ifndef GLOBALS_CELL_FLAGS_H
#define GLOBALS_CELL_FLAGS_H
#include "common.h"

/* The record of g_cell_flags, g_level_active_flags: spent completed flags. */
typedef struct CellFlags {
    /* 0x000 */ u8 unk_000[1124];
    /* 0x464 */ u8 spent[1];
} CellFlags;

#endif
