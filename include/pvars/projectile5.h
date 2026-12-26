#ifndef PVARS_PROJECTILE5_H
#define PVARS_PROJECTILE5_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3773.
 * Its update: projectile_l16_update.
 */
typedef struct Projectile5Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 speed;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 frames;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0xC];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 damage;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 pad_65[0x3];
    /* 0x68 */ u8 unk_68;
} Projectile5Vars;

#endif /* PVARS_PROJECTILE5_H */
