#ifndef PVARS_EFFECT_SPAWNER2724_H
#define PVARS_EFFECT_SPAWNER2724_H

#include "common.h"

/*
 * Class 2724.
 * Its update: effect_spawner_update_l02.
 */
typedef struct EffectSpawner2724Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0x8C];
} EffectSpawner2724Vars;

typedef char EffectSpawner2724VarsSizeCheck[(sizeof(EffectSpawner2724Vars) == 0x90) ? 1 : -1];

#endif /* PVARS_EFFECT_SPAWNER2724_H */
