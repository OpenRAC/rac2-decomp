#ifndef PVARS_ARMED_ENEMY_H
#define PVARS_ARMED_ENEMY_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ArmedEnemyVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x13];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x9];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x8];
    /* 0x69 */ u8 unk_69;
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x15];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x2];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x60];
    /* 0xFC */ f32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x4];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x40];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x50];
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 pad_1D8[0xE];
    /* 0x1E6 */ u8 unk_1E6;
    /* 0x1E7 */ u8 pad_1E7[0x1];
    /* 0x1E8 */ u8 unk_1E8;
    /* 0x1E9 */ u8 unk_1E9;
    /* 0x1EA */ u8 pad_1EA[0x16];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x8D];
    /* 0x291 */ u8 unk_291;
    /* 0x292 */ u8 unk_292;
    /* 0x293 */ u8 pad_293[0x1D];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x14];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ void *partner;
    /* 0x2E4 */ void *child;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s16 timer;
    /* 0x2F6 */ s16 unk_2F6;
    /* 0x2F8 */ s16 unk_2F8;
    /* 0x2FA */ s16 unk_2FA;
    /* 0x2FC */ s16 delay;
} ArmedEnemyVars;

#endif /* PVARS_ARMED_ENEMY_H */
