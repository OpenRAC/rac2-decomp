#ifndef PVARS_WATER_RAFT_H
#define PVARS_WATER_RAFT_H

#include "structs/moby_blocks.h"

/*
 * Class 2823.
 * Its update: water_raft_update.
 */
typedef struct WaterRaftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 rotation_b[4];
    /* 0x70 */ f32 tilt_velocity[2];
    /* 0x78 */ u8 pad_78[0x8];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 highest_z;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ s32 linked_moby;
    /* 0x90 */ f32 wobble_phase;
    /* 0x94 */ f32 wobble_turn;
    /* 0x98 */ u8 pad_98[0x8];
    /* 0xA0 */ s32 is_in_water;
    /* 0xA4 */ u8 pad_A4[0xC];
} WaterRaftVars;

typedef char WaterRaftVarsSizeCheck[(sizeof(WaterRaftVars) == 0xB0) ? 1 : -1];

#endif /* PVARS_WATER_RAFT_H */
