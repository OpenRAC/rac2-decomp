#ifndef STRUCTS_WEAPONS_GRAVITY_BOMB_PROJECTILE_UPDATE_H
#define STRUCTS_WEAPONS_GRAVITY_BOMB_PROJECTILE_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    Vec4 previous, position, velocity;
    unsigned char *hit;
    int *excluded;
    int mode;
    float radius, response, friction;
    int flags0, flags1, enabled, surface, active;
    float tolerance;
} BounceQuery;

/* Full transient query workspace. The exclusion list and vector members have
   the storage and natural alignment observed in the retail stack layout. */
typedef struct {
    Vec4 previous;
    int excluded[2];
    Vec4 aim;
    BounceQuery query;
    Vec4 point, normal, offset;
} BounceWorkspace;

#endif
