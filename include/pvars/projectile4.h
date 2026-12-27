#ifndef PVARS_PROJECTILE4_H
#define PVARS_PROJECTILE4_H

#include "common.h"

/*
 * Class 1502.
 * Its update: projectile_update_l09, shot_update_l16.
 */
typedef struct Projectile4Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 velocity[4];
    /* 0x40 */ s32 owner;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 timer_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 blast_radius;
    /* 0x54 */ f32 damage;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ f32 angle;
    /* 0x60 */ f32 push_strength;
    /* 0x64 */ u8 hit_kind;
    /* 0x65 */ u8 pad_65[0x3];
    /* 0x68 */ u8 hit_strength;
    /* 0x69 */ u8 pad_69[0x3];
} Projectile4Vars;

#endif /* PVARS_PROJECTILE4_H */
