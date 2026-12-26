#ifndef PVARS_COIN_GATED_H
#define PVARS_COIN_GATED_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 3279.
 * Its update: coin_gated_door_update.
 */
typedef struct CoinGatedVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 head_yaw;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 talk_distance;
    /* 0x074 */ u8 pad_074[0xC];
    /* 0x080 */ JointTurn head_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 look_frames;
    /* 0x118 */ s32 look_delay;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 idle_delay;
    /* 0x120 */ s32 linked_moby;
    /* 0x124 */ s32 is_open;
    /* 0x128 */ s32 cuboid_index;
    /* 0x12C */ u8 pad_12C[0x4];
} CoinGatedVars;

typedef char CoinGatedVarsSizeCheck[(sizeof(CoinGatedVars) == 0x130) ? 1 : -1];

#endif /* PVARS_COIN_GATED_H */
