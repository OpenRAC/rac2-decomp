#ifndef PVARS_SHOT_SPAWN_H
#define PVARS_SHOT_SPAWN_H

#include "common.h"

/*
 * Class 3684.
 * Its update: bouncing_l00_shot_update.
 */
typedef struct ShotSpawnVars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 mode;
    /* 0x30 */ s32 effect_slot;
} ShotSpawnVars;

#endif /* PVARS_SHOT_SPAWN_H */
