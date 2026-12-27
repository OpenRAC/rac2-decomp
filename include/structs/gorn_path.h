#ifndef STRUCTS_GORN_PATH_H
#define STRUCTS_GORN_PATH_H

#include "common.h"

/* A path of the ships in the Gorn mission. */

typedef struct GornPathPoint {
    float position[3];
    float action;
} GornPathPoint;

typedef struct GornPath {
    int count;
    int pad[3];
    GornPathPoint points[1];
} GornPath;

#endif
