#ifndef GLOBALS_MAP_OVERLAY_STATE_H
#define GLOBALS_MAP_OVERLAY_STATE_H
#include "common.h"

/* The record of g_map_overlay_state: map page and textures (was gMapOverlayState). */
typedef struct MapOverlayState {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ void *mask;
    /* 0x010 */ u8 pad_010[0x10];
    /* 0x020 */ void *entries;
    /* 0x024 */ u8 pad_024[0x4];
    /* 0x028 */ s32 stream;
    /* 0x02C */ u8 pad_02C[0xDC];
    /* 0x108 */ s32 cached_x[21];
    /* 0x15C */ s32 cached_y[21];
    /* 0x1B0 */ u8 pad_1B0[0x80];
    /* 0x230 */ s32 level;
    /* 0x234 */ s32 loaded;
    /* 0x238 */ void *source;
    /* 0x23C */ s32 source_level;
    /* 0x240 */ s32 source_size;
    /* 0x244 */ u8 pad_244[0x4];
    /* 0x248 */ void *header;
    /* 0x24C */ s32 image_vram;
    /* 0x250 */ s32 clut_vram;
    /* 0x254 */ s32 bufs[4];
    /* 0x264 */ u8 pad_264[0x4];
    /* 0x268 */ s32 texture[3];
    /* 0x274 */ u8 pad_274[0x8];
    /* 0x27C */ s32 slots[5];
    /* 0x290 */ u8 pad_290[0xC];
    /* 0x29C */ s32 flags[5];
    /* 0x2B0 */ s32 selected;
} MapOverlayState;

#endif
