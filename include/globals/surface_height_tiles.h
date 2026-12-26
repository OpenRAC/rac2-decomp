#ifndef GLOBALS_SURFACE_HEIGHT_TILES_H
#define GLOBALS_SURFACE_HEIGHT_TILES_H
#include "common.h"

/* One entry of g_surface_height_tiles: tile array of heights (was gSurfaceHeightTiles). */
typedef struct SurfaceHeightTiles {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ u8 pad_00C[0x12];
    /* 0x01E */ u16 flags;
    /* 0x020 */ u8 pad_020[0x1170];
} SurfaceHeightTiles;

#endif
