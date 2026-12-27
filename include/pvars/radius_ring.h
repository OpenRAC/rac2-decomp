#ifndef PVARS_RADIUS_RING_H
#define PVARS_RADIUS_RING_H

#include "common.h"

struct Moby;

/*
 * An object with a ring that shows how far it reaches.
 * Its function: DrawMobyRadiusRing.
 */
typedef struct RadiusRingVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ f32 radius;
} RadiusRingVars;

#endif /* PVARS_RADIUS_RING_H */
