#ifndef GLOBALS_MAP_MARKER_ENTRY_H
#define GLOBALS_MAP_MARKER_ENTRY_H
#include "common.h"

/* One entry of g_map_marker_table: x y fourth per entry. */
typedef struct MapMarkerEntry {
    /* 0x000 */ s32 first;
    /* 0x004 */ s32 second;
    /* 0x008 */ s32 third;
    /* 0x00C */ s32 fourth;
} MapMarkerEntry;

#endif
