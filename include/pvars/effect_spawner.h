#ifndef PVARS_EFFECT_SPAWNER_H
#define PVARS_EFFECT_SPAWNER_H

#include "common.h"

/*
 * Class 2477.
 * Its update: effect_l17_spawner_update.
 */
typedef struct EffectSpawnerVars {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x7C];
} EffectSpawnerVars;

typedef char EffectSpawnerVarsSizeCheck[(sizeof(EffectSpawnerVars) == 0x90) ? 1 : -1];

#endif /* PVARS_EFFECT_SPAWNER_H */
