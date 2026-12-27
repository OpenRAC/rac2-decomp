#ifndef STRUCTS_LEVELS_HERO_LAUNCH_HIT_EFFECT_H
#define STRUCTS_LEVELS_HERO_LAUNCH_HIT_EFFECT_H

#include "common.h"
#include "structs/vector.h"

typedef struct Vecs {
    VecQuad a;
    VecQuad b;
    VecQuad unused[3];
    VecQuad c;
    VecQuad d;
} Vecs;

#endif
