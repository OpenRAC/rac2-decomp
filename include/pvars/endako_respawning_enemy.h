#ifndef PVARS_ENDAKO_RESPAWNING_ENEMY_H
#define PVARS_ENDAKO_RESPAWNING_ENEMY_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum EndakoRespawningEnemyBehavior {
    ENDAKO_BOT_IS_CALM = 0,
    ENDAKO_BOT_IS_ALERT = 1,
    ENDAKO_BOT_FIGHTS = 2,
    ENDAKO_BOT_WAS_HIT = 3,
    ENDAKO_BOT_IS_BROKEN = 4
};

/* Moby.state */
enum EndakoRespawningEnemyState {
    ENDAKO_BOT_WALKS = 1,
    ENDAKO_BOT_WALKS_BACK = 2,
    ENDAKO_BOT_TURNS = 3,
    ENDAKO_BOT_LOOKS_AROUND = 4,
    ENDAKO_BOT_AIMS = 5,
    ENDAKO_BOT_CHARGES = 6,
    ENDAKO_BOT_LANDS = 8,
    ENDAKO_BOT_LEAVES_START = 9
};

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
    /* 0x210 */ JointTurn joint0_turn;
    /* 0x290 */ s32 path;
    /* 0x294 */ s32 aim_target;
    /* 0x298 */ u8 pad_298[0x4];
    /* 0x29C */ s32 is_fast;
    /* 0x2A0 */ s32 home_cuboid;
    /* 0x2A4 */ s32 respawns;
    /* 0x2A8 */ s32 cuboid_index;
    /* 0x2AC */ s32 has_noticed;
    /* 0x2B0 */ f32 home[4];
    /* 0x2C0 */ f32 velocity_x;
    /* 0x2C4 */ f32 velocity_y;
    /* 0x2C8 */ s32 velocity_z;
    /* 0x2CC */ u8 pad_2CC[0x4];
    /* 0x2D0 */ s16 idle_delay;
    /* 0x2D2 */ s16 timer_2D2;
    /* 0x2D4 */ u8 pad_2D4[0x2];
    /* 0x2D6 */ s16 was_hit;
    /* 0x2D8 */ s32 timer_2D8;
    /* 0x2DC */ u8 pad_2DC[0x4];
    /* 0x2E0 */ f32 turn_side;
    /* 0x2E4 */ s32 timer_2E4;
    /* 0x2E8 */ f32 phase;
    /* 0x2EC */ u8 pad_2EC[0x4];
} EndakoRespawningEnemyVars;

typedef char EndakoRespawningEnemyVarsSizeCheck[(sizeof(EndakoRespawningEnemyVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_ENDAKO_RESPAWNING_ENEMY_H */
