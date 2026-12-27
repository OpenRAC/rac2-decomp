#ifndef STRUCTS_WEAPONS_MEGATURRET_UPDATE_H
#define STRUCTS_WEAPONS_MEGATURRET_UPDATE_H

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    Vec4f from,to,velocity;
    Moby *object;
    int *filter;
    int mode;
    float radius,step,scale;
    int zero48,zero4c,flag;
    int surface;
    int flag58;
    float epsilon;
} Sweep;

#endif
