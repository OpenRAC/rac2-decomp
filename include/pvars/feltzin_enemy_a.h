#ifndef PVARS_FELTZIN_ENEMY_A_H
#define PVARS_FELTZIN_ENEMY_A_H

#include "structs/moby_blocks.h"

/*
 * Class 3955.
 * Its update: feltzin_enemy_a_update.
 */
typedef struct FeltzinEnemyAVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 sound_26C;
    /* 0x270 */ s32 sound_270;
    /* 0x274 */ u8 pad_274[0xC];
} FeltzinEnemyAVars;

typedef char FeltzinEnemyAVarsSizeCheck[(sizeof(FeltzinEnemyAVars) == 0x280) ? 1 : -1];

#endif /* PVARS_FELTZIN_ENEMY_A_H */
