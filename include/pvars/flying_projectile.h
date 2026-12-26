#ifndef PVARS_FLYING_PROJECTILE_H
#define PVARS_FLYING_PROJECTILE_H

#include "common.h"

/*
 * Class 3751.
 * Its update: flying_projectile_update.
 */
typedef struct FlyingProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} FlyingProjectileVars;

#endif /* PVARS_FLYING_PROJECTILE_H */
