#ifndef STRUCTS_PARTICLES_DRIFT_H
#define STRUCTS_PARTICLES_DRIFT_H

#include "common.h"

/* Particle.data of PARTICLE_DRIFT: a puff that stops after a set distance. Speeds and distances are in 1/128 units. */
typedef struct {
    f32 direction[3];
    s32 color; /* without its alpha */
    u8 spin_speed;
    u8 life; /* what the timer started with */
    u8 alpha;
    u8 flags; /* DRIFT_* */
    u8 max_distance;
    u8 speed_start;
    u8 speed_end;
    u8 distance; /* flown so far */
    f32 size_start;
    f32 size_end;
} DriftMotion;

/* DriftMotion.flags */
#define DRIFT_FADES_OUT 1 /* its life is over */
#define DRIFT_STANDS_STILL 2 /* it has flown max_distance */

#endif /* STRUCTS_PARTICLES_DRIFT_H */
