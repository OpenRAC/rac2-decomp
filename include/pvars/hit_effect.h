#ifndef PVARS_HIT_EFFECT_H
#define PVARS_HIT_EFFECT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2465.
 * Its update: hit_effect_update.
 */
typedef struct HitEffectVars {
    /* 0x00 */ struct Moby *target;
} HitEffectVars;

#endif /* PVARS_HIT_EFFECT_H */
