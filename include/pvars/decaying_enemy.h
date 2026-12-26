#ifndef PVARS_DECAYING_ENEMY_H
#define PVARS_DECAYING_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 3207.
 * Its update: decaying_enemy_update.
 */
typedef struct DecayingEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ BreakableParts parts;
    /* 0x114 */ u8 pad_114[0x1C];
} DecayingEnemyVars;

typedef char DecayingEnemyVarsSizeCheck[(sizeof(DecayingEnemyVars) == 0x130) ? 1 : -1];

#endif /* PVARS_DECAYING_ENEMY_H */
