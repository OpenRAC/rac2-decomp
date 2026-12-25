#ifndef STRUCTS_PARTICLES_FALLING_DROP_H
#define STRUCTS_PARTICLES_FALLING_DROP_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_FALLING_DROP. */
typedef struct {
    f32 velocity[3];
    f32 floor_z; /* it has landed below this */
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    s16 kind;
    f32 size; /* at the start; the update does not read it */
} FallingDrop;

#endif /* STRUCTS_PARTICLES_FALLING_DROP_H */
