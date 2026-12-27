#ifndef GLOBALS_FORMAT_ROOT_H
#define GLOBALS_FORMAT_ROOT_H
#include "common.h"

/* The record of g_map_overlay_state_l00: rows selected active cache. */
typedef struct FormatRoot {
    /* 0x000 */ u8 *base;
    /* 0x004 */ s16 *info;
    /* 0x008 */ u8 pad_008[0x4];
    /* 0x00C */ u8 *bitmap;
    /* 0x010 */ u8 pad_010[0x10];
    /* 0x020 */ void *rows;
    /* 0x024 */ u8 pad_024[0x4];
    /* 0x028 */ s32 active;
    /* 0x02C */ u8 pad_02C[0xC];
    /* 0x038 */ u8 *samples;
    /* 0x03C */ u8 pad_03C[0x174];
    /* 0x1B0 */ u8 mask[32][4];
} FormatRoot;

#endif
