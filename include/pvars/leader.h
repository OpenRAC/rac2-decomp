#ifndef PVARS_LEADER_H
#define PVARS_LEADER_H

#include "structs/moby_blocks.h"

/*
 * Class 3806.
 * Its update: leader_update.
 */
typedef struct LeaderVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ BreakableParts parts;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ f32 target[4];
    /* 0x80 */ f32 velocity[4];
    /* 0x90 */ s32 ids[14];
    /* 0xC8 */ f32 bob_phase;
    /* 0xCC */ f32 bob_offset;
    /* 0xD0 */ f32 wobble_phase;
    /* 0xD4 */ f32 wobble_turn;
    /* 0xD8 */ f32 turn_velocity;
    /* 0xDC */ u8 pad_DC[0x4];
} LeaderVars;

typedef char LeaderVarsSizeCheck[(sizeof(LeaderVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_LEADER_H */
