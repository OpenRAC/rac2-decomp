#ifndef GLOBALS_MAP_SPOT_ENTRY_H
#define GLOBALS_MAP_SPOT_ENTRY_H
#include "common.h"

/* One entry of g_map_spot_table: 21 map spot rows (was gMapSpotTable). */
typedef struct MapSpotEntry {
    /* 0x000 */ s32 first;
    /* 0x004 */ s32 second;
    /* 0x008 */ s32 text;
    /* 0x00C */ f32 scale;
} MapSpotEntry;

#endif
