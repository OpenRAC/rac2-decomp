#ifndef STRUCTS_GAMEPLAY_TESLA_BARRIER_UPDATE_H
#define STRUCTS_GAMEPLAY_TESLA_BARRIER_UPDATE_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    char pad0[0x46];
    short category;
} MobyInfo;

typedef struct {
    char pad0[4];
    Moby *moby;
    char pad8[8];
    float dx,dy,dz;
} ParticleOwner;

#endif
