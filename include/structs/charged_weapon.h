#ifndef STRUCTS_CHARGED_WEAPON_H
#define STRUCTS_CHARGED_WEAPON_H

#include "common.h"

/* The weapon that charges up: its timer, charge and glow. */

typedef struct {
    float f[4];
} __attribute__((aligned(16))) ChargeWeaponVec;

typedef struct {
    float values[18];
    char pad[8];
    ChargeWeaponVec a, b;
    char tail[16];
} ChargeWeaponEffect;

typedef struct {
    float timer;
    int handle, anim, unknown;
    float charge, angle;
    char pad[8];
    ChargeWeaponVec origin;
    float gap, sine, gap2, cosine;
} ChargeWeaponVars;

#endif
