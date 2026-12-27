#ifndef STRUCTS_RANDOM_PATH_H
#define STRUCTS_RANDOM_PATH_H

#include "common.h"
#include "structs/vector.h"

/* A path as the number of its points and the points. */

typedef struct {
    int count;
    int pad[3];
    VecQuad pts[1];
} RandomPath;

#endif
