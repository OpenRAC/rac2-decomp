#ifndef PVARS_EFFECT_SPAWNER4769_H
#define PVARS_EFFECT_SPAWNER4769_H

#include "common.h"

/*
 * Class 4769.
 * Its update: effect_l07_spawner_update.
 */
typedef struct EffectSpawner4769Vars {
    /* 0x00 */ s32 is_blocked; /* not 0: a hit does nothing */
    /* 0x04 */ u8 pad_04[0xC];
} EffectSpawner4769Vars;

typedef char EffectSpawner4769VarsSizeCheck[(sizeof(EffectSpawner4769Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_EFFECT_SPAWNER4769_H */
