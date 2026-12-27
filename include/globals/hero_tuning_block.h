#ifndef GLOBALS_HERO_TUNING_BLOCK_H
#define GLOBALS_HERO_TUNING_BLOCK_H
#include "common.h"

/* The record of g_hero_joint_eases_l22: FLD floats. */
typedef struct HeroTuningBlock {
    /* 0x000 */ u8 pad_000[0x11DC];
    /* 0x11DC */ f32 rate;
    /* 0x11E0 */ u8 pad_11E0[0x118];
    /* 0x12F8 */ f32 negative_angle;
    /* 0x12FC */ u8 pad_12FC[0x38];
    /* 0x1334 */ f32 unk_1334;
    /* 0x1338 */ f32 unk_1338;
    /* 0x133C */ u8 pad_133C[0xB0];
    /* 0x13EC */ f32 unk_13EC;
    /* 0x13F0 */ u8 pad_13F0[0x68];
    /* 0x1458 */ f32 angle;
    /* 0x145C */ u8 pad_145C[0x38];
    /* 0x1494 */ f32 unk_1494;
    /* 0x1498 */ f32 unk_1498;
} HeroTuningBlock;

#endif
