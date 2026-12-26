#ifndef PVARS_TARGET_SEEKING_PROJECTILE_H
#define PVARS_TARGET_SEEKING_PROJECTILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2690.
 * Its update: UpdateTargetSeekingProjectile.
 */
typedef struct TargetSeekingProjectileVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ struct Moby *owner;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 speed;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x2];
    /* 0x6E */ s16 effect_slot;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s8 color_78;
    /* 0x79 */ s8 color_79;
    /* 0x7A */ s8 color_7A;
    /* 0x7B */ s8 color_7B;
    /* 0x7C */ s8 unk_7C;
    /* 0x7D */ u8 pad_7D[0x1];
    /* 0x7E */ u16 unk_7E;
} TargetSeekingProjectileVars;

#endif /* PVARS_TARGET_SEEKING_PROJECTILE_H */
