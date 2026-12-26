#ifndef PVARS_EXPLODING_TRAIL_PROJECTILE_H
#define PVARS_EXPLODING_TRAIL_PROJECTILE_H

#include "common.h"

/*
 * Class 3755.
 * Its update: UpdateExplodingTrailProjectile.
 */
typedef struct ExplodingTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ void *unk_34;
} ExplodingTrailProjectileVars;

#endif /* PVARS_EXPLODING_TRAIL_PROJECTILE_H */
