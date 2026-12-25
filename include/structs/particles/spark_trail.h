#ifndef STRUCTS_PARTICLES_SPARK_TRAIL_H
#define STRUCTS_PARTICLES_SPARK_TRAIL_H

#include "common.h"

/*
 * PARTICLE_SPARK_TRAIL: a spark that draws a streak behind it. It keeps the length of its fade in
 * Particle.spin, the colour of the tail in Particle.size and the width of the head in
 * Particle.position[3].
 */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 gravity;
} SparkMotion;

/* Its Particle.data. */
typedef struct {
    /* 0x00 */ f32 tail[4]; /* the far end of the streak; tail[3] is always 2 */
    /* 0x10 */ SparkMotion motion;
} SparkTrail;

#endif /* STRUCTS_PARTICLES_SPARK_TRAIL_H */
