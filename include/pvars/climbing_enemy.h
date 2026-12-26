#ifndef PVARS_CLIMBING_ENEMY_H
#define PVARS_CLIMBING_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 4396.
 * Its update: climbing_enemy_update.
 */
typedef struct ClimbingEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ u8 pad_230[0x80];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 range;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x10];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 pad_2F4[0x8];
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ void *unk_300;
    /* 0x304 */ void *unk_304;
    /* 0x308 */ u8 pad_308[0x4];
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ u8 pad_310[0xC];
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0x5C];
} ClimbingEnemyVars;

typedef char ClimbingEnemyVarsSizeCheck[(sizeof(ClimbingEnemyVars) == 0x380) ? 1 : -1];

#endif /* PVARS_CLIMBING_ENEMY_H */
