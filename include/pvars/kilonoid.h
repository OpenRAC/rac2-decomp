#ifndef PVARS_KILONOID_H
#define PVARS_KILONOID_H

#include "common.h"

struct Moby;

/*
 * Class 2818 (MOBY_CLASS_KILONOID).
 * Its update: kilonoid_update.
 */
typedef struct KilonoidVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x1];
    /* 0x25 */ s8 unk_25;
    /* 0x26 */ s8 unk_26;
    /* 0x27 */ s8 unk_27;
    /* 0x28 */ struct Moby *target;
    /* 0x2C */ s32 kilonoid_state;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0x2];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ f32 unk_60[4];
} KilonoidVars;

#endif /* PVARS_KILONOID_H */
