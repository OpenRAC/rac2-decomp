#ifndef STRUCTS_CHARGED_PROJECTILE_H
#define STRUCTS_CHARGED_PROJECTILE_H

#include "common.h"

/* The shot of a charged weapon, and its light. */

typedef union {
    unsigned int q __attribute__((mode(TI)));
    struct { float x,y,z,w; } f;
} ChargedVec;

typedef struct {
    float inner, outer;
    char pad[8];
    ChargedVec position;
} ChargedLight;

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
} ChargedProjectileState;

#endif
