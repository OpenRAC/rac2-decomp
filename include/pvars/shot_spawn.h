#ifndef PVARS_SHOT_SPAWN_H
#define PVARS_SHOT_SPAWN_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 3684.
 * Its update: bouncing_l00_shot_update.
 */
typedef struct ShotSpawnVars {
    /* 0x00 */ Vec4 velocity;
    /* 0x10 */ Vec4 axis;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 bounces;
    /* 0x28 */ s32 trail;
    /* 0x2C */ s32 mode;
    /* 0x30 */ s32 effect_slot;
} ShotSpawnVars;

#endif /* PVARS_SHOT_SPAWN_H */
