#ifndef STRUCTS_EFFECTS_EMIT_EXPLOSION_PARTICLES_H
#define STRUCTS_EFFECTS_EMIT_EXPLOSION_PARTICLES_H

#include "common.h"

typedef struct {
    char pad0[0xD4];
    unsigned char *a;
    char pad1[0x98];
    unsigned char *b;
} EffectTextures;

typedef struct {
    int unused, mode;
    char pad[2];
    unsigned char alpha, life;
    char padC[16];
    float growth;
} EffectParticleData;

#endif
