#ifndef GLOBALS_ROUTE_PATH_ENTRY_H
#define GLOBALS_ROUTE_PATH_ENTRY_H
#include "common.h"

/* One entry of g_paths_alt2, g_paths_l04: route pointers indexed by id. */
typedef struct RoutePathEntry {
    /* 0x000 */ s32 count;
    /* 0x004 */ u8 pad_004[12];
    /* 0x010 */ f32 point0[3];
    /* 0x01C */ f32 length;
} RoutePathEntry;

#endif
