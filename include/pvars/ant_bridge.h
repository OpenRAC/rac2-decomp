#ifndef PVARS_ANT_BRIDGE_H
#define PVARS_ANT_BRIDGE_H

#include "structs/moby_blocks.h"

/*
 * Class 2453 (MOBY_CLASS_ANT_BRIDGE).
 * Its update: ant_bridge_update.
 */
typedef struct AntBridgeVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 anchor_offset[4];
    /* 0x70 */ s32 anchor_moby;
    /* 0x74 */ f32 rate;
    /* 0x78 */ s32 frames;
    /* 0x7C */ s32 sound;
} AntBridgeVars;

typedef char AntBridgeVarsSizeCheck[(sizeof(AntBridgeVars) == 0x80) ? 1 : -1];

#endif /* PVARS_ANT_BRIDGE_H */
