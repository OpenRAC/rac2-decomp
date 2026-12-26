#ifndef PVARS_FLYING_ENEMY_H
#define PVARS_FLYING_ENEMY_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct FlyingEnemyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x12];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0x14];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xC4];
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 pad_151[0x1F];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ s16 unk_178;
    /* 0x17A */ u8 pad_17A[0x2];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0xCC];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x24];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ f32 target[4];
    /* 0x2B0 */ void *unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
} FlyingEnemyVars;

#endif /* PVARS_FLYING_ENEMY_H */
