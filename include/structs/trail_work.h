#ifndef STRUCTS_TRAIL_WORK_H
#define STRUCTS_TRAIL_WORK_H

#include "common.h"
#include "structs/vector.h"

/* Work space of the turrets' shots. */

typedef struct {
    VecQuad velocity;
    VecQuad basis[3];
    int f40, f44, handle;
    short f4C;
    signed char f4E;
    unsigned char f4F;
    int f50;
    int pad54;
    float f58;
    int pad5C;
    int f60, f64;
    void *owner;
    int pad6C;
    int f70;
} TrailWork;

#endif
