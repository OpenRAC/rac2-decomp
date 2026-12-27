#ifndef STRUCTS_WEAPONS_BOUNCER_SPAWN_DEBRIS_OBJECT_H
#define STRUCTS_WEAPONS_BOUNCER_SPAWN_DEBRIS_OBJECT_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    VecQuad velocity;
    VecQuad spin;
    u8 unknown20[4];
    int age;
    int life;
    int bounced;
    int shadow;
} DebrisState;

#endif
