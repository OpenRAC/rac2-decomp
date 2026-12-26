#ifndef GLOBALS_MAP_ENDPOINT_ENTRY_H
#define GLOBALS_MAP_ENDPOINT_ENTRY_H
#include "common.h"

/* One entry of D_001A93D0_gp, D_001A9490_gp, g_map_endpoint_table: x0 y0 x1 y1 per level. */
typedef struct MapEndpointEntry {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ f32 unk_01C;
} MapEndpointEntry;

#endif
