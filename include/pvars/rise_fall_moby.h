#ifndef PVARS_RISE_FALL_MOBY_H
#define PVARS_RISE_FALL_MOBY_H

#include "common.h"

/*
 * Class 4959.
 * Its update: rise_fall_moby_update.
 */
typedef struct RiseFallMobyVars {
    /* 0x00 */ f32 acceleration;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 ticks;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 surface;
    /* 0x44 */ s32 cuboid;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 start_alpha;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ s32 end_alpha;
    /* 0x80 */ s32 life;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ f32 end_size;
    /* 0x8C */ s32 timer;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
} RiseFallMobyVars;

typedef char RiseFallMobyVarsSizeCheck[(sizeof(RiseFallMobyVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_RISE_FALL_MOBY_H */
