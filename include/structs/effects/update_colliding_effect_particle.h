#ifndef STRUCTS_EFFECTS_UPDATE_COLLIDING_EFFECT_PARTICLE_H
#define STRUCTS_EFFECTS_UPDATE_COLLIDING_EFFECT_PARTICLE_H

#include "common.h"

typedef struct ParticleData {
    u8 type[4];
    int color;
    u8 spin, mode;
    short life;
    float size;
    float position[4];
    ParticleMotion motion;
} ParticleData;

#endif
