#ifndef GLOBALS_ROUTE_PATH_ENTRY_H
#define GLOBALS_ROUTE_PATH_ENTRY_H
#include "common.h"

/* One entry of g_race_route_table, g_route_path_table: route pointers indexed by id (was gRoutePathTable). */
typedef struct RoutePathEntry {
    /* 0x000 */ s32 count;
    /* 0x004 */ u8 unk_004[12];
    /* 0x010 */ f32 point0[3];
    /* 0x01C */ f32 length;
} RoutePathEntry;

#endif
