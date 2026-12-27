#ifndef STRUCTS_TRAIL_SLOT_H
#define STRUCTS_TRAIL_SLOT_H

#include "common.h"
#include "structs/vector.h"

/* One slot of the table of trails. */

typedef struct {
    VecQuad pos;
    VecQuad a;
    VecQuad b;
    VecQuad c;
    VecQuad d;
    short flag;
    short count;
    float t;
    float u;
    float rate;
} TrailSlot;

#endif
