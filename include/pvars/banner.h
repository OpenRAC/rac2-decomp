#ifndef PVARS_BANNER_H
#define PVARS_BANNER_H

#include "common.h"

/*
 * Class 4626.
 * Its update: banner_update.
 */
typedef struct BannerVars {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ f32 unk_010[4];
    /* 0x020 */ u8 pad_020[0x80];
    /* 0x0A0 */ f32 unk_0A0[4];
    /* 0x0B0 */ f32 unk_0B0[4];
    /* 0x0C0 */ u8 pad_0C0[0x80];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ f32 phase;
    /* 0x154 */ u8 pad_154[0x4];
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 rise;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 pad_168[0x8];
} BannerVars;

typedef char BannerVarsSizeCheck[(sizeof(BannerVars) == 0x170) ? 1 : -1];

#endif /* PVARS_BANNER_H */
