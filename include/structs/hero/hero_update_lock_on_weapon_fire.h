#ifndef STRUCTS_HERO_HERO_UPDATE_LOCK_ON_WEAPON_FIRE_H
#define STRUCTS_HERO_HERO_UPDATE_LOCK_ON_WEAPON_FIRE_H

#include "common.h"

typedef struct {
    char pad0[0x46];
    short kind;
} Type;

typedef struct {
    char pad0[0x10];
    float pos[4];
    unsigned char state;
    char pad1[3];
    Type *type;
    char pad2[0x34 - 0x28];
    unsigned short flags;
    char pad3[0x78 - 0x36];
    int colour;
    char pad4[0xc0 - 0x7c];
    float mat[16];
} HeroLockOnObject;

#endif
