#ifndef STRUCTS_EFFECTS_UPDATE_BEAM_DAMAGE_AND_PARTICLES_H
#define STRUCTS_EFFECTS_UPDATE_BEAM_DAMAGE_AND_PARTICLES_H

#include "common.h"

typedef struct {
    float v[4];
    char *owner;
    int flags;
    signed char b18;
    signed char b19;
    unsigned short h1A;
    float f1C;
    int f20;
} BeamDamageParticlesHit;

#endif
