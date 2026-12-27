#ifndef PVARS_TARGETED_HERO_LAUNCHER_H
#define PVARS_TARGETED_HERO_LAUNCHER_H

#include "common.h"

/*
 * Class 3845 (MOBY_CLASS_TARGETED_HERO_LAUNCHER).
 * Its update: UpdateTargetedHeroLauncher.
 */
typedef struct TargetedHeroLauncherVars {
    /* 0x00 */ s32 target_index;
    /* 0x04 */ s32 object_index;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ f32 position[4];
    /* 0x30 */ s32 sound;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 active;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ void *effect;
} TargetedHeroLauncherVars;

#endif /* PVARS_TARGETED_HERO_LAUNCHER_H */
