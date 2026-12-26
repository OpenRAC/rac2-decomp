#ifndef PVARS_FLYING_ENEMY3987_H
#define PVARS_FLYING_ENEMY3987_H

#include "structs/moby_blocks.h"

/*
 * Class 3987.
 * Its update: flying_l10_enemy_update.
 */
typedef struct FlyingEnemy3987Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 handle;
} FlyingEnemy3987Vars;

typedef char FlyingEnemy3987VarsSizeCheck[(sizeof(FlyingEnemy3987Vars) == 0x270) ? 1 : -1];

#endif /* PVARS_FLYING_ENEMY3987_H */
