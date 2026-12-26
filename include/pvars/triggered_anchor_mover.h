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
    /* 0x050 */ u8 pad_050[0x58];
    /* 0x0A8 */ f32 angle;
    /* 0x0AC */ u8 pad_0AC[0x14];
    /* 0x0C0 */ f32 height_offset;
    /* 0x0C4 */ u8 pad_0C4[0x3C];
} TriggeredAnchorMoverVars;

typedef char TriggeredAnchorMoverVarsSizeCheck[(sizeof(TriggeredAnchorMoverVars) == 0x100) ? 1 : -1];

#endif /* PVARS_TRIGGERED_ANCHOR_MOVER_H */
