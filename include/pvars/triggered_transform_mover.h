#ifndef PVARS_TRIGGERED_TRANSFORM_MOVER_H
#define PVARS_TRIGGERED_TRANSFORM_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Classes 2717, 2727.
 * Its update: UpdateTriggeredTransformMover.
 */
typedef struct TriggeredTransformMoverVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 start_rotation[4];
    /* 0x80 */ f32 move[4];
    /* 0x90 */ f32 turn_x;
    /* 0x94 */ f32 turn_y;
    /* 0x98 */ f32 turn_z;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 cuboid_index;
    /* 0xA4 */ f32 move_frames;
    /* 0xA8 */ u8 is_done;
    /* 0xA9 */ u8 is_loop;
    /* 0xAA */ s16 wait_frames;
    /* 0xAC */ f32 amount;
    /* 0xB0 */ s32 timer;
    /* 0xB4 */ u8 pad_B4[0x4];
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ u8 pad_BC[0x4];
} TriggeredTransformMoverVars;

typedef char TriggeredTransformMoverVarsSizeCheck[(sizeof(TriggeredTransformMoverVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_TRIGGERED_TRANSFORM_MOVER_H */
