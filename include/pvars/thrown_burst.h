#ifndef PVARS_THROWN_BURST_H
#define PVARS_THROWN_BURST_H

#include "common.h"

/*
 * Class 3031.
 * Its update: falling_debris_update_2_l04, thrown_burst_projectile_update.
 */
typedef struct ThrownBurstVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 direction[4];
    /* 0x30 */ f32 origin[4];
    /* 0x40 */ s32 owner;
    /* 0x44 */ s32 timer;
    /* 0x48 */ s32 player;
    /* 0x4C */ s32 frames;
    /* 0x50 */ s32 burst_index;
    /* 0x54 */ s32 has_landed;
    /* 0x58 */ s32 burst_count;
    /* 0x5C */ s32 burst_delay;
} ThrownBurstVars;

#endif /* PVARS_THROWN_BURST_H */
