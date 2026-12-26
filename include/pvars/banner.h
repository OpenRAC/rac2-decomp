#ifndef PVARS_BANNER_H
#define PVARS_BANNER_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct BannerVars {
    /* 0x00 */ u8 pad_00[0x148];
    /* 0x148 */ f32 base_height;
    /* 0x14C */ u8 pad_14C[0x4];
    /* 0x150 */ f32 phase;
    /* 0x154 */ u8 pad_154[0x4];
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 rise;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
} BannerVars;

#endif /* PVARS_BANNER_H */
