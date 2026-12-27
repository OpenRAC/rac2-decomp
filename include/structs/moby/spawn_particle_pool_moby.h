#ifndef STRUCTS_MOBY_SPAWN_PARTICLE_POOL_MOBY_H
#define STRUCTS_MOBY_SPAWN_PARTICLE_POOL_MOBY_H

#include "common.h"

typedef struct {
    float direction[4];
    int lifetime;
    int slot;
    float scale;
    int field_1C;
    char pad_20[0x10];
    int timer;
    int field_34;
    int field_38;
    int value;
    int owner_field_AA;
    int effect_slot;
} PoolState;

#endif
