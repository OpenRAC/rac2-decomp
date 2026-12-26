#ifndef PVARS_THROWN_PROJECTILE_H
#define PVARS_THROWN_PROJECTILE_H

#include "common.h"

/*
 * Class 3355.
 * Its update: thrown_l11_projectile_update.
 */
typedef struct ThrownProjectileVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} ThrownProjectileVars;

#endif /* PVARS_THROWN_PROJECTILE_H */
