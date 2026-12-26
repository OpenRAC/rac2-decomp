#ifndef PVARS_DESTRUCTIBLE_OBJECT_H
#define PVARS_DESTRUCTIBLE_OBJECT_H

#include "structs/moby_blocks.h"

/*
 * Class 4799.
 * Its update: destructible_object_update.
 */
typedef struct DestructibleObjectVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ s32 voice_index;
    /* 0x104 */ u8 pad_104[0xC];
} DestructibleObjectVars;

typedef char DestructibleObjectVarsSizeCheck[(sizeof(DestructibleObjectVars) == 0x110) ? 1 : -1];

#endif /* PVARS_DESTRUCTIBLE_OBJECT_H */
