#ifndef PVARS_LAUNCHED_PROJECTILE_H
#define PVARS_LAUNCHED_PROJECTILE_H

#include "common.h"

/*
 * Classes 2718, 2719.
 * Its update: launched_projectile_update.
 */
typedef struct LaunchedProjectileVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 segment;
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ s16 sound;
} LaunchedProjectileVars;

#endif /* PVARS_LAUNCHED_PROJECTILE_H */
