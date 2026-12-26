#ifndef GLOBALS_SCREEN_ADJUST_OFFSETS_H
#define GLOBALS_SCREEN_ADJUST_OFFSETS_H
#include "common.h"

/* One entry of g_fs_aa_buffer_table, g_screen_adjust_offsets: d-pad adjusted shorts (was gScreenAdjustOffsets). */
typedef struct ScreenAdjustOffsets {
    /* 0x000 */ u8 pad_000[0x150];
    /* 0x150 */ s16 width;
    /* 0x152 */ s16 height;
} ScreenAdjustOffsets;

#endif
