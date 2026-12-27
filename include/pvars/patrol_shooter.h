#ifndef PVARS_PATROL_SHOOTER_H
#define PVARS_PATROL_SHOOTER_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum PatrolShooterBehavior {
    PATROL_SHOOTER_IS_CALM = 0,
    PATROL_SHOOTER_IS_ALERT = 1, /* until attack_delay has run out */
    PATROL_SHOOTER_FIGHTS = 2,
    PATROL_SHOOTER_WAS_HIT = 3,
    PATROL_SHOOTER_PATROLS = 4
};

/* Moby.state */
enum PatrolShooterState {
    PATROL_SHOOTER_STANDS = 1,
    PATROL_SHOOTER_GESTURES = 2,
    PATROL_SHOOTER_GESTURES_ALERT = 3,
    PATROL_SHOOTER_WALKS = 4,
    PATROL_SHOOTER_LOOKS_AROUND = 5,
    PATROL_SHOOTER_WAKES = 6,
    PATROL_SHOOTER_LANDS = 7,
    PATROL_SHOOTER_FOLLOWS_PATH = 8,
    PATROL_SHOOTER_NOTICES = 9,
    PATROL_SHOOTER_CHASES = 10,
    PATROL_SHOOTER_SHOOTS = 11,
    PATROL_SHOOTER_HITS = 12,
    PATROL_SHOOTER_PAUSES = 13,
    PATROL_SHOOTER_STARTS_CHASE = 14
};

/*
 * Class 3002.
 * Its update: patrol_shooter_update.
 */
typedef struct PatrolShooterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ AimTarget aim;
    /* 0x220 */ s32 near_record;
    /* 0x224 */ s32 far_record;
    /* 0x228 */ s32 sees_near;
    /* 0x22C */ s32 sees_far;
    /* 0x230 */ s32 path_230;
    /* 0x234 */ s32 start_record;
    /* 0x238 */ s32 last_record;
    /* 0x23C */ s32 path;
    /* 0x240 */ u8 pad_240[0xA];
    /* 0x24A */ s16 attack_delay;
    /* 0x24C */ s16 timer;
    /* 0x24E */ u8 pad_24E[0xA];
    /* 0x258 */ s32 was_hit;
    /* 0x25C */ s32 alert_timer;
    /* 0x260 */ u8 route_nodes[0x200];
    /* 0x460 */ f32 home[4];
    /* 0x470 */ f32 step_speed;
    /* 0x474 */ f32 brake;
    /* 0x478 */ s32 path_point;
    /* 0x47C */ f32 turn_speed;
    /* 0x480 */ s32 node_count;
    /* 0x484 */ u8 pad_484[0x4];
    /* 0x488 */ s32 route_node;
    /* 0x48C */ s32 route_next;
    /* 0x490 */ u8 pad_490[0x2];
    /* 0x492 */ s16 is_alert;
    /* 0x494 */ f32 alert_scale;
    /* 0x498 */ s32 child_slot;
    /* 0x49C */ f32 turn_velocity;
    /* 0x4A0 */ JointTurn joint1_turn;
    /* 0x520 */ JointTurn joint2_turn;
    /* 0x5A0 */ s32 is_firing;
    /* 0x5A4 */ f32 goal_yaw;
    /* 0x5A8 */ s32 shots_fired;
    /* 0x5AC */ f32 distance;
    /* 0x5B0 */ f32 goal[4];
    /* 0x5C0 */ s32 has_ground;
    /* 0x5C4 */ s32 is_guard;
    /* 0x5C8 */ s32 is_startled;
    /* 0x5CC */ u8 pad_5CC[0x4];
} PatrolShooterVars;

typedef char PatrolShooterVarsSizeCheck[(sizeof(PatrolShooterVars) == 0x5D0) ? 1 : -1];

#endif /* PVARS_PATROL_SHOOTER_H */
