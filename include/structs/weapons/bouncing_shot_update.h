#ifndef STRUCTS_WEAPONS_BOUNCING_SHOT_UPDATE_H
#define STRUCTS_WEAPONS_BOUNCING_SHOT_UPDATE_H

#include "common.h"
#include "structs/move_query.h"
#include "structs/vector.h"

typedef struct EffectParticleExtension {
    int color, mode;
    short spin;
    unsigned char alpha, life;
} EffectParticleExtension;

typedef struct EffectWorkspace {
    Vec4 normal, old;
    union { Vec4 point; int excluded[2]; } params;
    Vec4 tmp;
    MoveQuery query;
    HitInfo hit;
    Vec4 offset, step;
} EffectWorkspace;

#endif
