#ifndef STRUCTS_PARTICLES_PART_UPDATE_DRIFTING_H
#define STRUCTS_PARTICLES_PART_UPDATE_DRIFTING_H

#include "common.h"
#include "structs/particle.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 distance_left; /* how far it still flies */
    s32 color_start;
    s32 color_end;
    u8 unk_1C;
    u8 life; /* what the timer started with */
    u8 spin_speed;
    u8 flags;
} DriftingMotion;

#endif
