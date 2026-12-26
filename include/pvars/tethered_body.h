#ifndef PVARS_TETHERED_BODY_H
#define PVARS_TETHERED_BODY_H

#include "structs/moby_blocks.h"

/*
 * Class 3976.
 * Its update: tethered_body_update.
 */
typedef struct TetheredBodyVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ MobyPush push;
    /* 0xA0 */ MobyRide ride;
    /* 0xE0 */ s32 extent;
    /* 0xE4 */ f32 start_yaw;
    /* 0xE8 */ u8 pad_E8[0x8];
} TetheredBodyVars;

typedef char TetheredBodyVarsSizeCheck[(sizeof(TetheredBodyVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_TETHERED_BODY_H */
