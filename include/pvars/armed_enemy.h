#ifndef PVARS_ARMED_ENEMY_H
#define PVARS_ARMED_ENEMY_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum ArmedEnemyBehavior {
    ARMED_ENEMY_WANDERS = 2,
    ARMED_ENEMY_AIMS = 3,
    ARMED_ENEMY_FIGHTS = 4,
    ARMED_ENEMY_GESTURES = 5,
    ARMED_ENEMY_IS_PUSHED = 6,
    ARMED_ENEMY_IS_HIT = 7
};

/* Moby.state */
enum ArmedEnemyState {
    ARMED_ENEMY_STANDS = 3,
    ARMED_ENEMY_WALKS = 6,
    ARMED_ENEMY_RUNS = 7,
    ARMED_ENEMY_SIDESTEPS_LEFT = 8,
    ARMED_ENEMY_SIDESTEPS_RIGHT = 9,
    ARMED_ENEMY_CIRCLES = 10,
    ARMED_ENEMY_BACKS_AWAY = 11,
    ARMED_ENEMY_LAUGHS = 12,
    ARMED_ENEMY_STARTS_SPIN = 13,
    ARMED_ENEMY_SPINS = 14,
    ARMED_ENEMY_ENDS_SPIN = 15,
    ARMED_ENEMY_STARTS_SWING = 16,
    ARMED_ENEMY_SWINGS = 17,
    ARMED_ENEMY_ENDS_SWING = 18
};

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
    /* 0x210 */ JointTurn joint4_turn;
    /* 0x290 */ Manipulator joint3_part;
    /* 0x2D0 */ f32 goal[4];
    /* 0x2E0 */ struct Moby *partner;
    /* 0x2E4 */ Moby *child;
    /* 0x2E8 */ f32 turn_direction;
    /* 0x2EC */ s32 group;
    /* 0x2F0 */ s32 aim_target;
    /* 0x2F4 */ s16 timer;
    /* 0x2F6 */ s16 fight_kind; /* 1: it has an attack turn of the arena, 2: it fights another robot */
    /* 0x2F8 */ s16 unk_2F8;
    /* 0x2FA */ s16 unk_2FA;
    /* 0x2FC */ s16 delay;
    /* 0x2FE */ u8 pad_2FE[0x2];
} ArmedEnemyVars;

typedef char ArmedEnemyVarsSizeCheck[(sizeof(ArmedEnemyVars) == 0x300) ? 1 : -1];

#endif /* PVARS_ARMED_ENEMY_H */
