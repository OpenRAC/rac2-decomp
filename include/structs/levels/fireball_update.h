#ifndef STRUCTS_LEVELS_FIREBALL_UPDATE_H
#define STRUCTS_LEVELS_FIREBALL_UPDATE_H

#include "common.h"

typedef struct {
    int pad0;
    int flags;
    u8 pad8[2];
    u8 alpha;
    u8 lifetime;
} ParticleRender;

#endif
