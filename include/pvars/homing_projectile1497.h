#ifndef PVARS_HOMING_PROJECTILE1497_H
#define PVARS_HOMING_PROJECTILE1497_H

#include "common.h"

struct Moby;

/*
 * Classes 1497 (MOBY_CLASS_SEEKER_PROJECTILE), 3329.
 * Its update: UpdateHomingProjectile.
 */
typedef struct HomingProjectile1497Vars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ struct Moby *target;
    /* 0x18 */ s16 lifetime_ticks;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s16 timer_54;
    /* 0x56 */ s16 timer_56;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 sound;
    /* 0x60 */ u8 pad_60[0x10];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ struct Moby *preset_target;
    /* 0x78 */ s32 mode;
    /* 0x7C */ f32 unk_7C;
} HomingProjectile1497Vars;

#endif /* PVARS_HOMING_PROJECTILE1497_H */
