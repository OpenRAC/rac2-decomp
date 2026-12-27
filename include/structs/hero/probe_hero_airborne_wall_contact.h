#ifndef STRUCTS_HERO_PROBE_HERO_AIRBORNE_WALL_CONTACT_H
#define STRUCTS_HERO_PROBE_HERO_AIRBORNE_WALL_CONTACT_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    unsigned char pad0[0x18];
    unsigned char *object;
    unsigned char pad1c[4];
    Vec4 point;
    unsigned char pad30[0x10];
    Vec4 normal;
} WallContactHit;

#endif
