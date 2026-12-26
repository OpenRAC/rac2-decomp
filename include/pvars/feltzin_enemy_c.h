#ifndef PVARS_FELTZIN_ENEMY_C_H
#define PVARS_FELTZIN_ENEMY_C_H

#include "structs/moby_blocks.h"

/*
 * Class 4341.
 * Its update: feltzin_enemy_c_update.
 */
typedef struct FeltzinEnemyCVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 pad_26C[0x4];
} FeltzinEnemyCVars;

typedef char FeltzinEnemyCVarsSizeCheck[(sizeof(FeltzinEnemyCVars) == 0x270) ? 1 : -1];

#endif /* PVARS_FELTZIN_ENEMY_C_H */
