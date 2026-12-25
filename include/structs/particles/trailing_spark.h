#ifndef STRUCTS_PARTICLES_TRAILING_SPARK_H
#define STRUCTS_PARTICLES_TRAILING_SPARK_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_TRAILING_SPARK. */
typedef struct {
    f32 velocity[4];
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    s16 has_trail; /* it drops smaller sparks */
    f32 size; /* at the start */
} TrailingSpark;

#endif /* STRUCTS_PARTICLES_TRAILING_SPARK_H */
