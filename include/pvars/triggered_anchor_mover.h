#ifndef PVARS_TRIGGERED_ANCHOR_MOVER_H
#define PVARS_TRIGGERED_ANCHOR_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Classes 2220, 2365.
 * Its update: UpdateTriggeredAnchorMover.
 */
typedef struct TriggeredAnchorMoverVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x40];
    /* 0x090 */ s32 source0;
    /* 0x094 */ s32 source1;
    /* 0x098 */ s32 active_state;
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ s32 destination0;
    /* 0x0A4 */ s32 destination1;
    /* 0x0A8 */ f32 angle;
    /* 0x0AC */ f32 delay;
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ s32 unk_B4;
    /* 0x0B8 */ s32 blocked;
    /* 0x0BC */ s32 cooldown;
    /* 0x0C0 */ f32 height_offset;
    /* 0x0C4 */ s32 direction;
    /* 0x0C8 */ u8 pad_0C8[0x38];
} TriggeredAnchorMoverVars;

typedef char TriggeredAnchorMoverVarsSizeCheck[(sizeof(TriggeredAnchorMoverVars) == 0x100) ? 1 : -1];

#endif /* PVARS_TRIGGERED_ANCHOR_MOVER_H */
