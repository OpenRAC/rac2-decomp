#ifndef PVARS_FELTZIN_PROJECTILE_H
#define PVARS_FELTZIN_PROJECTILE_H

#include "common.h"

struct Moby;

/*
 * Class 4090.
 * Its update: UpdateFeltzinProjectile.
 */
typedef struct FeltzinProjectileVars {
    /* 0x00 */ s32 life;
    /* 0x04 */ struct Moby *owner;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 color_20;
    /* 0x24 */ u32 color_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
} FeltzinProjectileVars;

#endif /* PVARS_FELTZIN_PROJECTILE_H */
