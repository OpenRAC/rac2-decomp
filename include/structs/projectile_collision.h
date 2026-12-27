#ifndef STRUCTS_PROJECTILE_COLLISION_H
#define STRUCTS_PROJECTILE_COLLISION_H

#include "common.h"
#include "structs/vector.h"

/* What a shot hit, where, and which way the surface faces. */

typedef struct {
    char pad[0x18];
    char *hit;
    int count;
    Vec4 point;
    char gap[0x10];
    Vec4 normal;
} ProjectileCollision;

#endif
