#ifndef PVARS_PROJECTILE4_H
#define PVARS_PROJECTILE4_H

#include "common.h"

/*
 * Class 1502.
 * Its update: projectile_l09_update, shot_l16_update.
 */
typedef struct Projectile4Vars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0xC];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 damage;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 pad_65[0x3];
    /* 0x68 */ u8 unk_68;
} Projectile4Vars;

#endif /* PVARS_PROJECTILE4_H */
