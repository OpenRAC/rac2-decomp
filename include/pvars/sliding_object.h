#ifndef PVARS_SLIDING_OBJECT_H
#define PVARS_SLIDING_OBJECT_H

#include "structs/moby_blocks.h"

/*
 * Class 3029.
 * Its update: sliding_object_update.
 */
typedef struct SlidingObjectVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ HitReaction reaction;
    /* 0x0D0 */ TargetInfo info;
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0xF0];
} SlidingObjectVars;

typedef char SlidingObjectVarsSizeCheck[(sizeof(SlidingObjectVars) == 0x200) ? 1 : -1];

#endif /* PVARS_SLIDING_OBJECT_H */
