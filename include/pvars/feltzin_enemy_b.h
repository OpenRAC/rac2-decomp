#ifndef PVARS_FELTZIN_ENEMY_B_H
#define PVARS_FELTZIN_ENEMY_B_H

#include "structs/moby_blocks.h"

/*
 * Class 3958.
 * Its update: feltzin_enemy_b_update.
 */
typedef struct FeltzinEnemyBVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 target;
    /* 0x264 */ s32 is_leaving;
    /* 0x268 */ s32 delay;
    /* 0x26C */ s32 left_engine;
    /* 0x270 */ s32 right_engine;
    /* 0x274 */ s32 sound;
    /* 0x278 */ u8 pad_278[0x8];
} FeltzinEnemyBVars;

typedef char FeltzinEnemyBVarsSizeCheck[(sizeof(FeltzinEnemyBVars) == 0x280) ? 1 : -1];

#endif /* PVARS_FELTZIN_ENEMY_B_H */
