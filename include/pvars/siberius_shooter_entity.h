#ifndef PVARS_SIBERIUS_SHOOTER_ENTITY_H
#define PVARS_SIBERIUS_SHOOTER_ENTITY_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SiberiusShooterEntityVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0xE];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x1B];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x18];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x8];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x40];
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ u8 pad_D4[0x58];
    /* 0x12C */ f32 turn;
    /* 0x130 */ u8 pad_130[0x2];
    /* 0x132 */ u16 unk_132;
    /* 0x134 */ u16 unk_134;
    /* 0x136 */ u8 pad_136[0x3A];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x84];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ void *unk_220;
    /* 0x224 */ u8 pad_224[0x8C];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 cuboid_index;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x8];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x4];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x14];
    /* 0x314 */ void *platform;
    /* 0x318 */ u8 pad_318[0x8];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ f32 unk_324;
    /* 0x328 */ u8 pad_328[0x28];
    /* 0x350 */ s32 unk_350;
} SiberiusShooterEntityVars;

#endif /* PVARS_SIBERIUS_SHOOTER_ENTITY_H */
