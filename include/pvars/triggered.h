#ifndef PVARS_TRIGGERED_H
#define PVARS_TRIGGERED_H

#include "structs/moby_blocks.h"

/*
 * Classes 3803, 4422.
 * Its update: triggered_move_to_target_update.
 */
typedef struct TriggeredVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 start_rotation[4];
    /* 0x80 */ s32 target_index;
    /* 0x84 */ f32 move_frames;
    /* 0x88 */ f32 amount;
    /* 0x8C */ s32 linked_moby;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91;
    /* 0x92 */ u8 unk_92;
    /* 0x93 */ u8 unk_93;
    /* 0x94 */ s32 linked_moby_2;
    /* 0x98 */ s32 cuboid;
    /* 0x9C */ u8 pad_9C[0x4];
} TriggeredVars;

typedef char TriggeredVarsSizeCheck[(sizeof(TriggeredVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_TRIGGERED_H */
