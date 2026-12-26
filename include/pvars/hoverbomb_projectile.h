#ifndef PVARS_HOVERBOMB_PROJECTILE_H
#define PVARS_HOVERBOMB_PROJECTILE_H

#include "common.h"

/*
 * Class 1496 (MOBY_CLASS_HOVERBOMB_PROJECTILE).
 * Its update: hoverbomb_projectile_update.
 */
typedef struct HoverbombProjectileVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 previous_fuse;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s16 timer_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 sound;
    /* 0x44 */ s32 timer_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 unk_50[4];
} HoverbombProjectileVars;

#endif /* PVARS_HOVERBOMB_PROJECTILE_H */
