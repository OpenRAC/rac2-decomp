#ifndef STRUCTS_PARTICLES_SIZE_FADE_H
#define STRUCTS_PARTICLES_SIZE_FADE_H

#include "common.h"

/* Particle.data of PARTICLE_SIZE_FADE: a light that flies, along with the hero if it has to, and fades out. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 hero_offset[3]; /* its place from the hero */
    /* 0x1C */ s32 follows_hero;
} FlyingGlow;

#endif /* STRUCTS_PARTICLES_SIZE_FADE_H */
