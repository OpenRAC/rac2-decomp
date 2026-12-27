#ifndef PVARS_CLIMBING_ENEMY_H
#define PVARS_CLIMBING_ENEMY_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum ClimbingEnemyState {
    CLIMBER_STANDS = 1,
    CLIMBER_CLIMBS_TO_LINK = 2,
    CLIMBER_WALKS = 3,
    CLIMBER_TURNS = 4,
    CLIMBER_HITS = 5,
    CLIMBER_SLEEPS = 7,
    CLIMBER_WAKES = 8
};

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
    /* 0x230 */ JointTurn joint7_turn;
    /* 0x2B0 */ s32 aim_target;
    /* 0x2B4 */ f32 range;
    /* 0x2B8 */ s32 linked_moby;
    /* 0x2BC */ s32 wake_region;
    /* 0x2C0 */ u8 pad_2C0[0x10];
    /* 0x2D0 */ f32 start_position[4];
    /* 0x2E0 */ f32 goal[4];
    /* 0x2F0 */ s32 sees_target;
    /* 0x2F4 */ u8 pad_2F4[0x8];
    /* 0x2FC */ f32 parts_angle;
    /* 0x300 */ void *body_parts;
    /* 0x304 */ void *weapon;
    /* 0x308 */ s32 group_glow_time;
    /* 0x30C */ s32 attack_delay;
    /* 0x310 */ s32 timer_310;
    /* 0x314 */ u8 pad_314[0x8];
    /* 0x31C */ s32 is_at_top;
    /* 0x320 */ s32 has_attacked;
    /* 0x324 */ u8 pad_324[0x5C];
} ClimbingEnemyVars;

typedef char ClimbingEnemyVarsSizeCheck[(sizeof(ClimbingEnemyVars) == 0x380) ? 1 : -1];

#endif /* PVARS_CLIMBING_ENEMY_H */
