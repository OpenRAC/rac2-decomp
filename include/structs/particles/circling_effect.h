#ifndef STRUCTS_PARTICLES_CIRCLING_EFFECT_H
#define STRUCTS_PARTICLES_CIRCLING_EFFECT_H

#include "common.h"

/* Particle.data of a particle that goes round a point once and is gone (part_create_orbiting_effect). */
typedef struct {
    f32 *center; /* 0x00: x, y, z, and then the angle where it ends */
    f32 radius; /* 0x04 */
    f32 angle; /* 0x08 */
    f32 angle_step; /* 0x0C: per frame */
    f32 size_step; /* 0x10 */
    s16 spin_speed; /* 0x14 */
} CirclingEffect;

#endif
