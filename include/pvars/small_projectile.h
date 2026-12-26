#ifndef PVARS_SMALL_PROJECTILE_H
#define PVARS_SMALL_PROJECTILE_H

#include "common.h"

/*
 * Class 2943.
 * Its update: small_projectile_update.
 */
typedef struct SmallProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 owner;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 platform;
} SmallProjectileVars;

#endif /* PVARS_SMALL_PROJECTILE_H */
