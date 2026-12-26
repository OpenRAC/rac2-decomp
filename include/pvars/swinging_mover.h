#ifndef PVARS_SWINGING_MOVER_H
#define PVARS_SWINGING_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Class 2788.
 * Its update: swinging_mover_update.
 */
typedef struct SwingingMoverVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ MobyRide ride;
    /* 0x060 */ f32 start_position[4];
    /* 0x070 */ s32 has_child;
    /* 0x074 */ s32 cuboid_index;
    /* 0x078 */ s32 sound;
    /* 0x07C */ f32 angle_step;
    /* 0x080 */ f32 swing_time;
    /* 0x084 */ f32 second_length;
    /* 0x088 */ f32 first_length;
    /* 0x08C */ s32 timer;
    /* 0x090 */ f32 second_end[4];
    /* 0x0A0 */ f32 first_end[4];
    /* 0x0B0 */ f32 pivot[4];
    /* 0x0C0 */ f32 swing_axis[4];
    /* 0x0D0 */ u8 pad_0D0[0x10];
    /* 0x0E0 */ struct Moby *children[4];
    /* 0x0F0 */ f32 child_distances[4];
    /* 0x100 */ u8 pad_100[0x10];
} SwingingMoverVars;

typedef char SwingingMoverVarsSizeCheck[(sizeof(SwingingMoverVars) == 0x110) ? 1 : -1];

#endif /* PVARS_SWINGING_MOVER_H */
