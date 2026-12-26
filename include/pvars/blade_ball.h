#ifndef PVARS_BLADE_BALL_H
#define PVARS_BLADE_BALL_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct BladeBallVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u16 unk_3C;
    /* 0x3E */ u8 pad_3E[0x12];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ u16 unk_52;
    /* 0x54 */ u8 pad_54[0xC];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x18];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ u32 unk_98;
    /* 0x9C */ u8 pad_9C[0x44];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ u8 pad_E4[0x1C];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x50];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0xC];
    /* 0x170 */ f32 angle_170;
    /* 0x174 */ f32 angle_174;
    /* 0x178 */ f32 angle_178;
    /* 0x17C */ u8 pad_17C[0x4];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ void *unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ s32 closest;
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ s32 slot;
    /* 0x1A0 */ u32 unk_1A0;
    /* 0x1A4 */ u32 unk_1A4;
    /* 0x1A8 */ u32 unk_1A8;
    /* 0x1AC */ u32 unk_1AC;
    /* 0x1B0 */ u32 unk_1B0;
    /* 0x1B4 */ u16 unk_1B4;
    /* 0x1B6 */ s16 unk_1B6;
    /* 0x1B8 */ u16 unk_1B8;
    /* 0x1BA */ s16 alert_delay;
} BladeBallVars;

#endif /* PVARS_BLADE_BALL_H */
