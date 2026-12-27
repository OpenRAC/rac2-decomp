#ifndef STRUCTS_LEVELS_UPDATE_GATE_COURSE_H
#define STRUCTS_LEVELS_UPDATE_GATE_COURSE_H

#include "common.h"
#include "structs/vector.h"

typedef union {
    struct {
        float x, y, z, w;
    } v;
    VecQuad q;
} GateVec;

typedef struct GatePath {
    int count;
    char pad04[12];
    GateVec points[0];
} GatePath;

typedef struct GateObject {
    char pad00[0x10];
    GateVec position;
    char pad20[0x10];
    u8 opacity, pad31;
    u16 drawFlags, flags;
    char pad36[0x32];
    void *state;
    char pad6c[0x3e];
    short classId;
    char padac[0x14];
    GateVec forward, right, up;
} GateObject;

#endif
