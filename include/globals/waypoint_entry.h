#ifndef GLOBALS_WAYPOINT_ENTRY_H
#define GLOBALS_WAYPOINT_ENTRY_H
#include "common.h"

/* One entry of g_waypoint_table: 128-byte entries with position and rotation (was gWaypointTable). */
typedef struct WaypointEntry {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ u8 middle[48];
    /* 0x070 */ f32 rotation[4];
} WaypointEntry;

#endif
