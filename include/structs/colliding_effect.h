#ifndef STRUCTS_COLLIDING_EFFECT_H
#define STRUCTS_COLLIDING_EFFECT_H

#include "common.h"

/* Particles that bounce: the limits they share, and how one of them moves. */

typedef struct ParticleConfig {
    float force[4];
    float minimum[4];
    float maximum[4];
    float sizeStep, spinStep, alphaStep, bounce, damping;
    float alphaMin, alphaMax;
    float colorStep[3], colorMin[3], colorMax[3];
    int flags;
    float sizeMin, sizeMax;
    char *owner;
} ParticleConfig;

typedef struct ParticleMotion {
    float velocity[3];
    ParticleConfig *config;
    float alpha, spin;
    u8 fractional[3], direction;
} ParticleMotion;

#endif
