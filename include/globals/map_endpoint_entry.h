#ifndef GLOBALS_MAP_ENDPOINT_ENTRY_H
#define GLOBALS_MAP_ENDPOINT_ENTRY_H
#include "common.h"

/* One entry of D_001A93D0_gp, D_001A9490_gp, g_map_endpoint_table: x0 y0 x1 y1 per level. */
typedef struct MapEndpointEntry {
    /* 0x000 */ f32 x0;
    /* 0x004 */ f32 y0;
    /* 0x008 */ f32 x1;
    /* 0x00C */ f32 y1;
    /* 0x010 */ f32 u0;
    /* 0x014 */ f32 v0;
    /* 0x018 */ f32 u1;
    /* 0x01C */ f32 v1;
} MapEndpointEntry;

#endif
