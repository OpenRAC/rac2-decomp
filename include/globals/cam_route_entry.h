#ifndef GLOBALS_CAM_ROUTE_ENTRY_H
#define GLOBALS_CAM_ROUTE_ENTRY_H
#include "common.h"

/* One entry of g_cam_route_table: entries with path and value. */
typedef struct CamRouteEntry {
    /* 0x000 */ s8 unk_000[16];
    /* 0x010 */ void *path;
    /* 0x014 */ s8 unk_014[12];
} CamRouteEntry;

#endif
