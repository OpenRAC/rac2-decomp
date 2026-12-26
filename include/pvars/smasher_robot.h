#ifndef PVARS_SMASHER_ROBOT_H
#define PVARS_SMASHER_ROBOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SmasherRobotVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x5];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x5];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x13];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x1F];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x20];
    /* 0xBC */ s8 unk_BC;
    /* 0xBD */ s8 unk_BD;
    /* 0xBE */ s8 unk_BE;
    /* 0xBF */ s8 unk_BF;
    /* 0xC0 */ u8 pad_C0[0x2];
    /* 0xC2 */ s8 unk_C2;
    /* 0xC3 */ s8 unk_C3;
    /* 0xC4 */ u8 pad_C4[0xC];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ f32 unk_E4;
    /* 0xE8 */ u8 pad_E8[0x18];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0x74];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x74];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x230];
    /* 0x470 */ f32 unk_470[4];
    /* 0x480 */ f32 unk_480[4];
    /* 0x490 */ s32 unk_490;
    /* 0x494 */ f32 speed;
    /* 0x498 */ u8 pad_498[0x4];
    /* 0x49C */ f32 angle;
    /* 0x4A0 */ u8 pad_4A0[0x4];
    /* 0x4A4 */ void *target_record;
    /* 0x4A8 */ u8 pad_4A8[0x4];
    /* 0x4AC */ f32 unk_4AC;
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ s32 unk_4B4;
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ u8 pad_4BC[0x8];
    /* 0x4C4 */ s32 unk_4C4;
    /* 0x4C8 */ s16 unk_4C8;
    /* 0x4CA */ s16 unk_4CA;
    /* 0x4CC */ s16 unk_4CC;
    /* 0x4CE */ s16 sub_state;
    /* 0x4D0 */ s16 unk_4D0;
    /* 0x4D2 */ s16 unk_4D2;
} SmasherRobotVars;

#endif /* PVARS_SMASHER_ROBOT_H */
