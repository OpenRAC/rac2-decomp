#ifndef PVARS_SECURITY_ROBOT_H
#define PVARS_SECURITY_ROBOT_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum SecurityRobotBehavior {
    SECURITY_ROBOT_WANDERS = 2,
    SECURITY_ROBOT_AIMS = 3,
    SECURITY_ROBOT_FIGHTS = 4,
    SECURITY_ROBOT_GESTURES = 5,
    SECURITY_ROBOT_IS_PUSHED = 6,
    SECURITY_ROBOT_IS_HIT = 7
};

/* Moby.state */
enum SecurityRobotState {
    SECURITY_ROBOT_STANDS = 3,
    SECURITY_ROBOT_WALKS = 6,
    SECURITY_ROBOT_RUNS = 7,
    SECURITY_ROBOT_SIDESTEPS_LEFT = 8,
    SECURITY_ROBOT_SIDESTEPS_RIGHT = 9,
    SECURITY_ROBOT_CIRCLES = 10,
    SECURITY_ROBOT_BACKS_AWAY = 11,
    SECURITY_ROBOT_LAUGHS = 12
};

/*
 * Class 3480.
 * Its update: security_robot_update.
 */
typedef struct SecurityRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ JointTurn joint4_turn;
    /* 0x2B0 */ Manipulator part_2B0;
    /* 0x2F0 */ f32 last_target[4];
    /* 0x300 */ u8 pad_300[0x20];
    /* 0x320 */ f32 anchor[4];
    /* 0x330 */ f32 goal[4];
    /* 0x340 */ f32 turn_center[4];
    /* 0x350 */ struct Moby *partner;
    /* 0x354 */ struct Moby *child;
    /* 0x358 */ f32 turn_speed;
    /* 0x35C */ s32 group;
    /* 0x360 */ s32 aim_target;
    /* 0x364 */ s16 fire_timer;
    /* 0x366 */ s16 fight_kind; /* 1: it has an attack turn of the arena, 2: it fights another robot */
    /* 0x368 */ s16 has_fired;
    /* 0x36A */ s16 shots_left;
    /* 0x36C */ s16 mode;
    /* 0x36E */ s16 active;
} SecurityRobotVars;

typedef char SecurityRobotVarsSizeCheck[(sizeof(SecurityRobotVars) == 0x370) ? 1 : -1];

#endif /* PVARS_SECURITY_ROBOT_H */
