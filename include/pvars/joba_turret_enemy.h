#ifndef PVARS_JOBA_TURRET_ENEMY_H
#define PVARS_JOBA_TURRET_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 3572.
 * Its update: flamethrower_l11_robot_update.
 */
typedef struct JobaTurretEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x50];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x4];
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ f32 unk_2B0[4];
    /* 0x2C0 */ u8 pad_2C0[0x4];
    /* 0x2C4 */ void *unk_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ s16 unk_2D2;
    /* 0x2D4 */ s16 mode;
    /* 0x2D6 */ u16 timer;
    /* 0x2D8 */ s16 active;
    /* 0x2DA */ s16 unk_2DA;
    /* 0x2DC */ u8 pad_2DC[0x84];
} JobaTurretEnemyVars;

typedef char JobaTurretEnemyVarsSizeCheck[(sizeof(JobaTurretEnemyVars) == 0x360) ? 1 : -1];

#endif /* PVARS_JOBA_TURRET_ENEMY_H */
