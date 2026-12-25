#ifndef STRUCTS_PARTICLES_SPARK_EMITTING_H
#define STRUCTS_PARTICLES_SPARK_EMITTING_H

#include "common.h"

/* Particle.data of PARTICLE_SPARK_EMITTING. */
typedef struct {
    f32 velocity[4];
    f32 scale;
    f32 full_size; /* the size at scale 1, as a part of PARTICLE_SIZE_ONE */
    s16 age; /* in frames */
    s16 spin_speed; /* only the low byte counts */
    f32 surface_z;
} SparkEmitting;

#endif /* STRUCTS_PARTICLES_SPARK_EMITTING_H */
