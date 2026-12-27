#ifndef STRUCTS_TRACKING_EFFECT_H
#define STRUCTS_TRACKING_EFFECT_H

#include "common.h"

/* The hit that a homing shot reports. */

/* the record the collision query and the damage call read */
typedef struct {
    float v[4] __attribute__((aligned(16)));
    u8 *obj;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    float f1C;
    s32 f20;
} TrackingEffectQuery;

#endif
