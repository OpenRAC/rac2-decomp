#ifndef GLOBALS_SHIP_PATH_ENTRY_H
#define GLOBALS_SHIP_PATH_ENTRY_H
#include "common.h"

/* One entry of g_ship_path_table: path records by id. */
typedef struct ShipPathEntry {
    /* 0x000 */ s32 count;
    /* 0x004 */ u8 pad_004[0x18];
    /* 0x01C */ f32 angle;
} ShipPathEntry;

#endif
