#ifndef STRUCTS_LEVELS_UPDATE_CHARGED_PROJECTILE_EFFECTS_H
#define STRUCTS_LEVELS_UPDATE_CHARGED_PROJECTILE_EFFECTS_H

#include "common.h"

typedef struct {
    ChargedVec velocity;
    int charge, age;
    char pad18[0x14];
    short light, triggered;
    ChargedVec orientation;
    short kind, pad42;
    int override;
    char pad48[8];
    ChargedVec direction;
} ChargedProjectileEffectsState;

typedef struct {
    float inner, outer;
    char pad[8];
    ChargedVec position;
} Light413;

#endif
