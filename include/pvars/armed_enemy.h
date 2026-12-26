#ifndef PVARS_ARMED_ENEMY_H
#define PVARS_ARMED_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 2506.
 * Its update: armed_enemy_update_combat.
 */
typedef struct ArmedEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x81];
    /* 0x291 */ u8 unk_291;
    /* 0x292 */ u8 unk_292;
    /* 0x293 */ u8 pad_293[0x1D];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x14];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ void *partner;
    /* 0x2E4 */ Moby *child;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s16 timer;
    /* 0x2F6 */ s16 unk_2F6;
    /* 0x2F8 */ s16 unk_2F8;
    /* 0x2FA */ s16 unk_2FA;
    /* 0x2FC */ s16 delay;
    /* 0x2FE */ u8 pad_2FE[0x2];
} ArmedEnemyVars;

typedef char ArmedEnemyVarsSizeCheck[(sizeof(ArmedEnemyVars) == 0x300) ? 1 : -1];

#endif /* PVARS_ARMED_ENEMY_H */
