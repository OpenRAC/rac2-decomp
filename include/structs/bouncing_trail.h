#ifndef STRUCTS_BOUNCING_TRAIL_H
#define STRUCTS_BOUNCING_TRAIL_H

#include "common.h"

/* A trail particle: its speed, life and size. */

/* Spawns moby 0xF5D at pos moving along vel: copies both in, sets its colour and life
   from *scale, and builds its three-point trail (vel, vel + offset from the pos's
   reference point, and that again) with zeroed fourth components. */
typedef struct {
    float vel[4];
    int life;
    int f14;
    int f18;
    float scale;
} BouncingTrailVars;

#endif
