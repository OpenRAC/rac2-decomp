#ifndef STRUCTS_WEAPONS_PROJECTILE_SPAWN_TARGETED_H
#define STRUCTS_WEAPONS_PROJECTILE_SPAWN_TARGETED_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    float position[3];
    Moby *owner, *target;
    float scale, speed, spread, turn;
    unsigned short life;
    unsigned char enabled, active;
    float phase;
    int material;
    float basis[4], argument[4];
    int sound;
} SpawnData;

#endif
