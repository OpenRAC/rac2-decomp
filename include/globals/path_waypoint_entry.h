#ifndef GLOBALS_PATH_WAYPOINT_ENTRY_H
#define GLOBALS_PATH_WAYPOINT_ENTRY_H
#include "common.h"

/* One entry of D_L12_001B2F8C_gp, g_path_waypoint_table: waypoint position. */
typedef struct PathWaypointEntry {
    /* 0x000 */ u8 transform[48];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ u8 pad_040[0x30];
    /* 0x070 */ f32 rotation[4];
} PathWaypointEntry;

#endif
