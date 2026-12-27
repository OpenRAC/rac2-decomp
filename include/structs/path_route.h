#ifndef STRUCTS_PATH_ROUTE_H
#define STRUCTS_PATH_ROUTE_H

#include "common.h"
#include "structs/vector.h"

/* A route as the number of its points and the points. */

typedef struct {
    int pointCount;
    int pad[3];
    Vec4 point[1];
} PathRoute;
/* A lift path of g_paths_l17. */
typedef struct {
    int count;                  /* 0x00 */
    u8 pad04[0x10 - 0x04];
    Vec4 points[1];              /* 0x10: count points */
} LiftPath;

#endif
