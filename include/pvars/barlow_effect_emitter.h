#ifndef PVARS_BARLOW_EFFECT_EMITTER_H
#define PVARS_BARLOW_EFFECT_EMITTER_H

#include "common.h"
#include "structs/moby.h"

struct Particle;

struct Moby;

/*
 * Class 3953.
 * Its update: barlow_effect_emitter_update.
 */
typedef struct BarlowEffectEmitterVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ struct Particle *child;
    /* 0x08 */ u8 pad_08[0x8];
} BarlowEffectEmitterVars;

typedef char BarlowEffectEmitterVarsSizeCheck[(sizeof(BarlowEffectEmitterVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BARLOW_EFFECT_EMITTER_H */
