#ifndef PVARS_CLOUD_PUFF_H
#define PVARS_CLOUD_PUFF_H

#include "structs/moby_blocks.h"

/*
 * Class 3981.
 * Its update: cloud_puff_update.
 */
typedef struct CloudPuffVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ s32 is_active;
    /* 0x268 */ s32 sound;
    /* 0x26C */ u8 pad_26C[0x4];
} CloudPuffVars;

typedef char CloudPuffVarsSizeCheck[(sizeof(CloudPuffVars) == 0x270) ? 1 : -1];

#endif /* PVARS_CLOUD_PUFF_H */
