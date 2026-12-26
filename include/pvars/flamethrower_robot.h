#ifndef PVARS_FLAMETHROWER_ROBOT_H
#define PVARS_FLAMETHROWER_ROBOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct FlamethrowerRobotVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ u16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x15];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u16 unk_88;
    /* 0x8A */ u8 pad_8A[0x2];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x34];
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
    /* 0x134 */ u8 pad_134[0x8];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0xC0];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0xAC];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x4];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x18];
    /* 0x2D4 */ void *unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u32 unk_2DC;
    /* 0x2E0 */ s16 unk_2E0;
    /* 0x2E2 */ u16 unk_2E2;
    /* 0x2E4 */ u16 unk_2E4;
    /* 0x2E6 */ u16 unk_2E6;
    /* 0x2E8 */ u16 alert_delay;
} FlamethrowerRobotVars;

#endif /* PVARS_FLAMETHROWER_ROBOT_H */
