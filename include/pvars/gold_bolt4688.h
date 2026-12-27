#ifndef PVARS_GOLD_BOLT4688_H
#define PVARS_GOLD_BOLT4688_H

#include "common.h"

/*
 * Class 4688.
 * Its update: GoldBoltUpdate.
 */
typedef struct GoldBolt4688Vars {
    /* 0x00 */ u32 owner_a;
    /* 0x04 */ s32 owner_b;
    /* 0x08 */ s32 owner_c;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 pad_0E[0x2];
    /* 0x10 */ f32 home[4];
    /* 0x20 */ f32 phases[4];
    /* 0x30 */ f32 ring_speeds[4];
    /* 0x40 */ s32 timers[3];
    /* 0x4C */ s32 effect;
    /* 0x50 */ f32 ring_sizes[4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 unk_6C;
} GoldBolt4688Vars;

#endif /* PVARS_GOLD_BOLT4688_H */
