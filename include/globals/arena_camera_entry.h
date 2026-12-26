#ifndef GLOBALS_ARENA_CAMERA_ENTRY_H
#define GLOBALS_ARENA_CAMERA_ENTRY_H
#include "common.h"

/* One entry of g_arena_camera_table: entries 128 bytes. */
typedef struct ArenaCameraEntry {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ u8 pad_040[0x30];
    /* 0x070 */ f32 rotation[4];
} ArenaCameraEntry;

#endif
