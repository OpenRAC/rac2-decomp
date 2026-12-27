#ifndef PVARS_EFFECT_SPAWNER_H
#define PVARS_EFFECT_SPAWNER_H

#include "common.h"

/*
 * Class 2477.
 * Its update: effect_spawner_update_l17.
 */
typedef struct EffectSpawnerVars {
    /* 0x00 */ u32 red;
    /* 0x04 */ u32 green;
    /* 0x08 */ u32 blue;
    /* 0x0C */ u32 alpha;
    /* 0x10 */ f32 scale;
    /* 0x14 */ u8 pad_14[0x7C];
} EffectSpawnerVars;

typedef char EffectSpawnerVarsSizeCheck[(sizeof(EffectSpawnerVars) == 0x90) ? 1 : -1];

#endif /* PVARS_EFFECT_SPAWNER_H */
