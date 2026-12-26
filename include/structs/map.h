#ifndef STRUCTS_MAP_H
#define STRUCTS_MAP_H

#include "common.h"

/* From rac1-decomp (include/structs/map.h, GPL-3.0): only what the code here uses. */

/* A place of a level that missions and icons of the map look at (global_map_points). */
typedef struct MapPoint {
    f32 x;
    f32 y;
    f32 angle;
    s32 state; /* MAP_POINT_* */
} MapPoint;

#endif /* STRUCTS_MAP_H */
