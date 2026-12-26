#ifndef PVARS_SECURITY_ROBOT_H
#define PVARS_SECURITY_ROBOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SecurityRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x1B];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x1D];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0xA2];
    /* 0x12C */ f32 gravity;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0x4C];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x1C];
    /* 0x1A0 */ f32 motion[4];
    /* 0x1B0 */ u8 pad_1B0[0x40];
    /* 0x1F0 */ f32 thresholds[4];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x1C];
    /* 0x220 */ void *unk_220;
    /* 0x224 */ u8 pad_224[0x8D];
    /* 0x2B1 */ u8 unk_2B1;
    /* 0x2B2 */ u8 unk_2B2;
    /* 0x2B3 */ u8 pad_2B3[0x1D];
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x14];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x30];
    /* 0x330 */ f32 unk_330[4];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ void *partner;
    /* 0x354 */ s32 child;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ u8 pad_364[0x2];
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ s16 unk_368;
    /* 0x36A */ s16 unk_36A;
    /* 0x36C */ s16 mode;
    /* 0x36E */ s16 active;
} SecurityRobotVars;

#endif /* PVARS_SECURITY_ROBOT_H */
