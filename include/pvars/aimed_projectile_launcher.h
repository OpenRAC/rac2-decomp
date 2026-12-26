#ifndef PVARS_AIMED_PROJECTILE_LAUNCHER_H
#define PVARS_AIMED_PROJECTILE_LAUNCHER_H

#include "common.h"

/*
 * Class 192 (MOBY_CLASS_BOMB_GLOVE).
 * Its update: UpdateAimedProjectileLauncher.
 */
typedef struct AimedProjectileLauncherVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
} AimedProjectileLauncherVars;

#endif /* PVARS_AIMED_PROJECTILE_LAUNCHER_H */
