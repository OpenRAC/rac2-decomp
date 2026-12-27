#ifndef STRUCTS_GAMEPLAY_WALK_PATH_UPDATE_H
#define STRUCTS_GAMEPLAY_WALK_PATH_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef union F32Bits {
    float f;
    unsigned int u;
} F32Bits;

typedef union Path_2160 {
    VecQuad q;
    float f[4];
    int count;
} Path_2160;

typedef struct PathData_2160 {
    int count;
    char pad04[12];
    Path_2160 points[1];
} PathData_2160;

#endif
