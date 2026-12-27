#ifndef STRUCTS_EFFECTS_UPDATE_BOUNCING_BLAST_PROJECTILE_H
#define STRUCTS_EFFECTS_UPDATE_BOUNCING_BLAST_PROJECTILE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    int ignored[3];
} CollisionShape;

typedef union {
    struct { Vec4 point, work, delta, difference, projection, perpendicular; } math;
    HitInfo impact;
} CollisionWorkspace;

#endif
