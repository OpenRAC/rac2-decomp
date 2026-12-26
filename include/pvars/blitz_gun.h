#ifndef PVARS_BLITZ_GUN_H
#define PVARS_BLITZ_GUN_H

#include "common.h"

/*
 * Class 1489 (MOBY_CLASS_BLITZ_GUN).
 * Its update: blitz_gun_update.
 */
typedef struct BlitzGunVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 startup;
    /* 0x08 */ s16 delay;
    /* 0x0A */ s16 cooldown;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 phase;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ s32 ticks;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} BlitzGunVars;

#endif /* PVARS_BLITZ_GUN_H */
