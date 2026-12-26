#ifndef PVARS_PROJECTILE_LAUNCHER_H
#define PVARS_PROJECTILE_LAUNCHER_H

#include "common.h"

/*
 * Class 562 (MOBY_CLASS_DECOY_GLOVE).
 * Its update: UpdateProjectileLauncher.
 */
typedef struct ProjectileLauncherVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
} ProjectileLauncherVars;

#endif /* PVARS_PROJECTILE_LAUNCHER_H */
