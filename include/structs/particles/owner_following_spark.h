#ifndef STRUCTS_PARTICLES_OWNER_FOLLOWING_SPARK_H
#define STRUCTS_PARTICLES_OWNER_FOLLOWING_SPARK_H

#include "structs/moby.h"

/* What many sparks share. */
typedef struct {
    s32 color_start;
    s32 color_end;
    s16 size_gain; /* in its whole life, in thousands */
    s16 size_start; /* in thousands */
    s32 life;
} SparkDef;

/* Particle.data of PARTICLE_OWNER_FOLLOWING_SPARK. */
typedef struct {
    f32 velocity[3];
    Moby *owner;
    f32 offset[3]; /* from the owner, turned with it */
    SparkDef *def;
} OwnerSpark;

#endif /* STRUCTS_PARTICLES_OWNER_FOLLOWING_SPARK_H */
