#ifndef PVARS_YETI_GROUP_SPAWNER_H
#define PVARS_YETI_GROUP_SPAWNER_H

#include "structs/moby_blocks.h"

/*
 * Class 4471.
 * Its update: yeti_group_spawner_update.
 */
typedef struct YetiGroupSpawnerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ HitReaction reaction;
    /* 0x120 */ u8 pad_120[0x8];
    /* 0x128 */ f32 force;
    /* 0x12C */ u8 pad_12C[0x24];
} YetiGroupSpawnerVars;

typedef char YetiGroupSpawnerVarsSizeCheck[(sizeof(YetiGroupSpawnerVars) == 0x150) ? 1 : -1];

#endif /* PVARS_YETI_GROUP_SPAWNER_H */
