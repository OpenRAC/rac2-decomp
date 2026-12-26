#ifndef PVARS_ROBOT_H
#define PVARS_ROBOT_H

#include "structs/moby_blocks.h"

/* Moby.behavior of both robots: what it wants; Moby.state is what it does for that. */
enum RobotBehavior {
    ROBOT_IS_CALM = 0,
    ROBOT_COMES = 1, /* to RobotVars.drop_point */
    ROBOT_WAITS_TO_DROP = 2, /* it hangs high up until it is called or shot down */
    ROBOT_IS_ALERT = 3, /* it looks around for a while */
    ROBOT_FIGHTS = 4,
    ROBOT_IS_HIT = 5,
    ROBOT_FALLS_AWAY = 6
};

/* Moby.state of both robots */
enum RobotState {
    ROBOT_STANDS = 1,
    ROBOT_STROLLS = 2,
    ROBOT_HANGS = 3,
    ROBOT_FALLS = 4,
    ROBOT_STARTS_FALL = 5,
    ROBOT_SLOWS = 7, /* above the ground */
    ROBOT_LANDS = 8,
    ROBOT_SEARCHES = 9,
    ROBOT_FLIES_TO_POINT = 10,
    ROBOT_NOTICES = 11,
    ROBOT_CHASES = 12,
    ROBOT_ATTACKS = 13,
    ROBOT_ENDS_ATTACK = 14,
    ROBOT_KNOCKED = 15,
    ROBOT_DROPS_OUT = 16
};

/* Moby class 2827, the robot with two blades: robot_update, group_enemy_init_update. */
typedef struct RobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ WanderState wander;
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ s32 near_area; /* it attacks what is in here, -1: whatever is within near_range */
    /* 0x254 */ s32 far_area; /* once it fights it goes on while the target is in here */
    /* 0x258 */ s32 target_near;
    /* 0x25C */ s32 target_far;
    /* 0x260 */ u8 unk_260[8];
    /* 0x268 */ f32 near_range;
    /* 0x26C */ f32 far_range;
    /* 0x270 */ s16 alert_timer; /* frames until it is calm again */
    /* 0x272 */ s16 action_delay; /* a timer that nothing here reads */
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ s16 alarmed; /* another robot of its group was hit */
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 starts_high; /* not 0: it hangs in the air at first */
    /* 0x280 */ f32 fall_velocity;
    /* 0x284 */ f32 approach_angle; /* it comes from this far beside the target; degrees until it starts */
    /* 0x288 */ s32 drop_point; /* where it flies to first, -1: nowhere */
    /* 0x28C */ f32 turn_velocity;
    /* 0x290 */ f32 level_velocity; /* with which it stands up straight */
    /* 0x294 */ s32 may_fight; /* the next one of its group gets this when it is hit */
    /* 0x298 */ f32 sway_phase[2];
    /* 0x2A0 */ Moby *blades[2]; /* class 2722 */
    /* 0x2A8 */ u8 unk_2A8[4];
    /* 0x2AC */ f32 blade_angle;
    /* 0x2B0 */ s32 trail_count;
    /* 0x2B4 */ s32 trail_last; /* of trail_position */
    /* 0x2B8 */ f32 trail_age;
    /* 0x2BC */ s32 fall_frames;
    /* 0x2C0 */ s32 fall_sound; /* -1: none */
    /* 0x2C4 */ s32 blades_stop;
    /* 0x2C8 */ s32 called_help; /* it did when it fell deep */
    /* 0x2CC */ f32 blade_damage;
    /* 0x2D0 */ s32 start_delay; /* frames until it attacks */
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 stroll_timer; /* frames until it stops for another animation */
    /* 0x2DC */ s32 strolls;
    /* 0x2E0 */ Moby *hit_box; /* class 2743: what can be hit while it hangs */
    /* 0x2E4 */ s32 falling;
    /* 0x2E8 */ f32 blade_speed; /* degrees per frame */
    /* 0x2EC */ s32 falls_away; /* a hit throws it off and it does not explode until it is down */
    /* 0x2F0 */ s32 walks_in_place; /* its walk goes on while it stands (assumed) */
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ s32 path; /* it follows this one before it attacks, -1: none */
    /* 0x2FC */ s32 glow_frame; /* the frame in which its group drew its glow */
    /* 0x300 */ f32 drop_position[4];
    /* 0x310 */ f32 body_position[4];
    /* 0x320 */ f32 trail_position[16][4]; /* only 4 are used */
    /* 0x420 */ f32 trail_quat[16][4];
    /* 0x520 */ f32 start_position[4];
    /* 0x530 */ JointTurn left_turn;
    /* 0x5B0 */ JointTurn right_turn;
} RobotVars;

/* Moby class 2826, the robot that hovers: hovering_robot_update, robot_init_check_health. The same up to 0x298. */
typedef struct HoveringRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ WanderState wander;
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ s32 near_area;
    /* 0x254 */ s32 far_area;
    /* 0x258 */ s32 target_near;
    /* 0x25C */ s32 target_far;
    /* 0x260 */ u8 unk_260[8];
    /* 0x268 */ f32 near_range;
    /* 0x26C */ f32 far_range;
    /* 0x270 */ s16 alert_timer;
    /* 0x272 */ s16 action_delay;
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ s16 alarmed;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 starts_high;
    /* 0x280 */ f32 fall_velocity;
    /* 0x284 */ f32 approach_angle;
    /* 0x288 */ s32 drop_point;
    /* 0x28C */ f32 turn_velocity;
    /* 0x290 */ f32 level_velocity;
    /* 0x294 */ s32 may_fight;
    /* 0x298 */ f32 flame_damage;
    /* 0x29C */ s32 calls_all; /* when it is hit every robot of class 2827 in its group may fight, not only one */
    /* 0x2A0 */ s32 fall_frames;
    /* 0x2A4 */ f32 sway_phase[2];
    /* 0x2AC */ Moby *hit_box;
    /* 0x2B0 */ s32 falling;
    /* 0x2B4 */ s32 debris_fades;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 stands_still;
    /* 0x2C0 */ s32 fall_sound;
    /* 0x2C4 */ u8 unk_2C4[0xBC];
    /* 0x380 */ f32 drop_position[4];
    /* 0x390 */ f32 glow_position[3][4]; /* joints 0, 1 and 2 */
    /* 0x3C0 */ f32 eye_position[4]; /* a glow a little in front of joint 3 */
    /* 0x3D0 */ JointTurn left_turn;
    /* 0x450 */ JointTurn right_turn;
} HoveringRobotVars;

typedef char RobotVarsSizeCheck[(sizeof(RobotVars) == 0x630 && sizeof(HoveringRobotVars) == 0x4D0) ? 1 : -1];

#endif /* PVARS_ROBOT_H */
