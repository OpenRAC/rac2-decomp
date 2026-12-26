#ifndef PVARS_FELTZIN_TARGET_SPAWNER_H
#define PVARS_FELTZIN_TARGET_SPAWNER_H

#include "structs/moby_blocks.h"

/*
 * Class 4378.
 * Its update: feltzin_target_spawner_update.
 */
typedef struct FeltzinTargetSpawnerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ HitReaction reaction;
    /* 0x230 */ TargetInfo info;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} FeltzinTargetSpawnerVars;

typedef char FeltzinTargetSpawnerVarsSizeCheck[(sizeof(FeltzinTargetSpawnerVars) == 0x270) ? 1 : -1];

#endif /* PVARS_FELTZIN_TARGET_SPAWNER_H */
