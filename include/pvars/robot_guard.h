#ifndef PVARS_ROBOT_GUARD_H
#define PVARS_ROBOT_GUARD_H

#include "structs/moby_blocks.h"

/* Moby.behavior: what it wants; Moby.state is what it does for that. */
enum RobotGuardBehavior {
    ROBOT_GUARD_IS_CALM = 0,
    ROBOT_GUARD_REMOVES_ITSELF = 4,
    ROBOT_GUARD_FIGHTS = 5,
    ROBOT_GUARD_GOES_TO_POINT = 6, /* along its path, to where it can see the hero */
    ROBOT_GUARD_IS_ABSENT = 7, /* not drawn until it sees the hero */
    ROBOT_GUARD_COMES = 8, /* along entry_path */
    ROBOT_GUARD_LOSES_TURN = 9,
    ROBOT_GUARD_WAITS_FOR_TURN = 10
};

/* Moby.state */
enum RobotGuardState {
    ROBOT_GUARD_WAITS_UNSEEN = 2,
    ROBOT_GUARD_FOLLOWS_ENTRY_PATH = 3,
    ROBOT_GUARD_STANDS_READY = 4,
    ROBOT_GUARD_RESTS = 5, /* at a point of its path */
    ROBOT_GUARD_CHARGES = 15, /* smoke comes out of its gun */
    ROBOT_GUARD_SHOOTS = 16,
    ROBOT_GUARD_REACTS = 17,
    ROBOT_GUARD_PATROLS = 21,
    ROBOT_GUARD_RELOADS = 23,
    ROBOT_GUARD_SWITCHES_OFF = 24
};

/* RobotGuardVars.hit_kind: why it is alert */
enum RobotGuardHitKind {
    ROBOT_GUARD_NOT_HIT = 0,
    ROBOT_GUARD_HIT_REACTS = 1,
    ROBOT_GUARD_HIT_OVER = 2,
    ROBOT_GUARD_HIT_HERO_NEAR = 3, /* no hit: the hero is within 8 */
    ROBOT_GUARD_HIT_DEAD = 5
};

/* The path-following Megacorp robot guard: robot_guard_update, robot_guard_init_update_state. */

typedef struct RobotGuardVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 unk_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ u8 unk_110[0x20];
    /* 0x130 */ AimTarget aim;
    /* 0x150 */ s32 sleep_area; /* it sees the hero in here */
    /* 0x154 */ s32 area;
    /* 0x158 */ s32 path; /* it walks along this one, -1: it removes itself */
    /* 0x15C */ u8 unk_15C[0x8];
    /* 0x164 */ s32 entry_path; /* it comes along this one first, -1: none */
    /* 0x168 */ s32 entry_point;
    /* 0x16C */ s32 returns_to_path; /* it goes back to path_point first */
    /* 0x170 */ MoveController move;
    /* 0x260 */ s16 alert_timer; /* frames until it forgets the hero */
    /* 0x262 */ s16 state_timer;
    /* 0x264 */ s32 path_point; /* where it is, or was last */
    /* 0x268 */ s32 next_point; /* -1: none */
    /* 0x26C */ s32 goal_point; /* the last one that it can see the hero from (assumed), -1: none */
    /* 0x270 */ Moby *target;
    /* 0x274 */ s16 hit_timer; /* frames until hit_kind is forgotten */
    /* 0x276 */ s16 sees_hero;
    /* 0x278 */ s32 hit_kind; /* ROBOT_GUARD_HIT_* */
    /* 0x27C */ u8 unk_27C[0x14];
    /* 0x290 */ s32 lost_count; /* how often it could see no point of its path */
    /* 0x294 */ s32 *attacker_slot; /* the one of its group that may attack, by its place in the moby table; -1: none */
    /* 0x298 */ s32 takes_turns; /* only one of its group attacks at a time */
    /* 0x29C */ s16 attack_turn_timer;
    /* 0x29E */ s16 wait_timer; /* for its turn */
    /* 0x2A0 */ s32 removes_itself;
    /* 0x2A4 */ s32 saves_death; /* it stays dead when the level is loaded again */
    /* 0x2A8 */ f32 min_height;
    /* 0x2AC */ u8 unk_2AC[0x4];
    /* 0x2B0 */ JointTurn head_turn;
} RobotGuardVars;

typedef char RobotGuardVarsSizeCheck[(sizeof(RobotGuardVars) == 0x330) ? 1 : -1];

#endif /* PVARS_ROBOT_GUARD_H */
