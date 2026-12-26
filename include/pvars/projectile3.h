#ifndef PVARS_PROJECTILE3_H
#define PVARS_PROJECTILE3_H

#include "common.h"

/*
 * Classes 2843, 2906.
 * Its update: projectile_l02_update.
 */
typedef struct Projectile3Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 approach_rate;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 damage;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 count_min;
    /* 0x76 */ u8 count_max;
    /* 0x77 */ u8 interval;
    /* 0x78 */ u8 unk_78;
    /* 0x79 */ u8 unk_79;
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 pad_7B[0x1];
    /* 0x7C */ s32 sound_id;
} Projectile3Vars;

#endif /* PVARS_PROJECTILE3_H */
