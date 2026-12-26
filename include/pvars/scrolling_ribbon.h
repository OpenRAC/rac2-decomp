#ifndef PVARS_SCROLLING_RIBBON_H
#define PVARS_SCROLLING_RIBBON_H

#include "structs/moby_blocks.h"

/*
 * Class 2683.
 * Its update: scrolling_ribbon_update.
 */
typedef struct ScrollingRibbonVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 fade_frames;
    /* 0x64 */ s32 start_timer;
    /* 0x68 */ f32 speed;
    /* 0x6C */ s32 timer;
    /* 0x70 */ f32 blend;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ s32 frames;
    /* 0x80 */ f32 last_position[4];
    /* 0x90 */ s32 light;
    /* 0x94 */ s32 goal_index;
    /* 0x98 */ f32 goal_distance;
    /* 0x9C */ u8 pad_9C[0x4];
} ScrollingRibbonVars;

typedef char ScrollingRibbonVarsSizeCheck[(sizeof(ScrollingRibbonVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_SCROLLING_RIBBON_H */
