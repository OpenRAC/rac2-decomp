#ifndef STRUCTS_PARTICLES_FALLING_SPARK_H
#define STRUCTS_PARTICLES_FALLING_SPARK_H

#include "common.h"

/* Particle.data of PARTICLE_FALLING_SPARK: a drop that flies and falls. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 mode; /* DROP_* */
    /* 0x14 */ s32 frames; /* when they are over it fades out */
    /* 0x18 */ f32 floor_z; /* below this it fades out too */
    /* 0x1C */ f32 gravity;
} FallingDrop;

/* FallingDrop.mode. */
#define DROP_HITS_NOTHING 0
#define DROP_RINGS_ON_WATER 1 /* it leaves a ring on water, and is gone where it hits anything */
#define DROP_SPLATS 2 /* it leaves a splat on what is not water; it falls down to height 0 */
#define DROP_RINGS_ON_HERO_WATER 3 /* it leaves a ring on the water the hero is in */

#endif /* STRUCTS_PARTICLES_FALLING_SPARK_H */
