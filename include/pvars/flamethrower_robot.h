#ifndef PVARS_FLAMETHROWER_ROBOT_H
#define PVARS_FLAMETHROWER_ROBOT_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum FlamethrowerRobotBehavior {
    FLAMETHROWER_ROBOT_WAITS = 2,
    FLAMETHROWER_ROBOT_FIGHTS = 3,
    FLAMETHROWER_ROBOT_WAS_HIT = 4
};

/* Moby.state */
enum FlamethrowerRobotState {
    FLAMETHROWER_ROBOT_IS_OFF = 1,
    FLAMETHROWER_ROBOT_ENTERS = 3,
    FLAMETHROWER_ROBOT_WALKS_ABOUT = 4,
    FLAMETHROWER_ROBOT_NOTICES = 5,
    FLAMETHROWER_ROBOT_ATTACKS = 7
};

/*
 * Class 3131 (MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER).
 * Its update: flamethrower_robot_update_l02.
 */
typedef struct FlamethrowerRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ JointTurn joint5_turn;
    /* 0x290 */ f32 joint1_pos[4];
    /* 0x2A0 */ f32 joint2_pos[4];
    /* 0x2B0 */ f32 glow_size;
    /* 0x2B4 */ u8 pad_2B4[0x4];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 flame_goal[4];
    /* 0x2D0 */ s32 group;
    /* 0x2D4 */ struct Moby *target;
    /* 0x2D8 */ f32 turn_direction;
    /* 0x2DC */ u32 aim_target;
    /* 0x2E0 */ s16 sees_target;
    /* 0x2E2 */ u16 was_hit;
    /* 0x2E4 */ u16 previous_state;
    /* 0x2E6 */ u16 previous_behavior;
    /* 0x2E8 */ u16 alert_delay;
    /* 0x2EA */ u8 pad_2EA[0x6];
} FlamethrowerRobotVars;

typedef char FlamethrowerRobotVarsSizeCheck[(sizeof(FlamethrowerRobotVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_FLAMETHROWER_ROBOT_H */
