#ifndef STRUCTS_PARTICLES_SPARK_H
#define STRUCTS_PARTICLES_SPARK_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_SPARK. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    s16 has_trail; /* it throws off small sparks */
    f32 start_size;
} SparkMotion;

#endif /* STRUCTS_PARTICLES_SPARK_H */
