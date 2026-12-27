#ifndef STRUCTS_RENDER_DRAW_MAP_OVERLAY_H
#define STRUCTS_RENDER_DRAW_MAP_OVERLAY_H

#include "common.h"

/* Adapted from Lombyte's project (GPL-3.0): src/assembly/textbin/ui/map/draw_map_overlay.c. */
typedef struct TagPtr {
    DmaTag *p;
} TagPtr;

typedef struct {
    s32 flags;
    u8 pad4[12];
} MapIdFlags;

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} MapIconBounds;

#endif
