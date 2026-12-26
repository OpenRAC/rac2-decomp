#ifndef PVARS_ENDAKO_RESPAWNING_ENEMY_H
#define PVARS_ENDAKO_RESPAWNING_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 4083 (MOBY_CLASS_MEGACORP_SWEEPER_BOT).
 * Its update: UpdateEndakoRespawningEnemy.
 */
typedef struct EndakoRespawningEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x80];
    /* 0x290 */ s32 path;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ u8 pad_298[0x4];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 cuboid_index;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ f32 unk_2B0[4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ f32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x4];
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ u8 pad_2D2[0x4];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 timer_2D8;
    /* 0x2DC */ u8 pad_2DC[0x4];
    /* 0x2E0 */ f32 unk_2E0;
    /* 0x2E4 */ s32 timer_2E4;
    /* 0x2E8 */ f32 phase;
    /* 0x2EC */ u8 pad_2EC[0x4];
} EndakoRespawningEnemyVars;

typedef char EndakoRespawningEnemyVarsSizeCheck[(sizeof(EndakoRespawningEnemyVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_ENDAKO_RESPAWNING_ENEMY_H */
