#ifndef PVARS_GUARD_H
#define PVARS_GUARD_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum GuardAltBehavior {
    GUARD_ALT_IS_CALM = 0,
    GUARD_ALT_IS_ALERT = 1, /* until alert_timer has run out */
    GUARD_ALT_FIGHTS = 2,
    GUARD_ALT_WAS_HIT = 3,
    GUARD_ALT_STANDS_GUARD = 4,
    GUARD_ALT_GUARDS_AND_FIGHTS = 5,
    GUARD_ALT_WAITS_FOR_OTHER = 6, /* until other_moby is gone */
    GUARD_ALT_LEAVES = 7,
    GUARD_ALT_HIDES = 8
};

/* Moby.state */
enum GuardAltState {
    GUARD_ALT_STANDS = 1,
    GUARD_ALT_FOLLOWS_WALK_PATH = 7,
    GUARD_ALT_PAUSES_ON_PATH = 8,
    GUARD_ALT_STARTS_RPS = 9, /* rock paper scissors with another guard */
    GUARD_ALT_PLAYS_RPS = 10,
    GUARD_ALT_ENDS_RPS = 11,
    GUARD_ALT_WAITS_FOR_RPS = 12,
    GUARD_ALT_LOOKS_AROUND = 13,
    GUARD_ALT_STARTS_PATROL = 14,
    GUARD_ALT_FOLLOWS_ATTACK_PATH = 15,
    GUARD_ALT_PATROLS = 16,
    GUARD_ALT_ENDS_PATROL = 17,
    GUARD_ALT_RUNS_TO_ATTACK_POINT = 18,
    GUARD_ALT_NOTICES = 19,
    GUARD_ALT_SHOOTS = 21,
    GUARD_ALT_SHOOTS_AND_SIDESTEPS = 22,
    GUARD_ALT_PAUSES = 23,
    GUARD_ALT_SHOOTS_FROM_VEHICLE = 24,
    GUARD_ALT_AIMS = 25,
    GUARD_ALT_FOLLOWS_LEAVE_PATH = 27,
    GUARD_ALT_RUNS_BACK = 29
};

/* The hand of a guard that plays rock, paper, scissors: each one beats the one before it (rps_judge_round). */
enum RpsHand { RPS_HAND_0 = 0, RPS_HAND_1 = 1, RPS_HAND_2 = 2 };

/* Moby.behavior of a guard, class 3747 */
enum GuardBehavior {
    GUARD_CALM = 0,
    GUARD_LOOKS_FOR_HERO = 1, /* it lost him */
    GUARD_FIGHTS = 2,
    GUARD_GOES_TO_WARN_POINT = 3,
    GUARD_IS_HIT = 4,
    GUARD_HIDES = 5, /* behind hiding_moby */
    GUARD_LEAVES_HIDING = 6,
    GUARD_BEHIND_SHIELD = 7,
    GUARD_ABSENT = 8 /* until it is called */
};

/* Moby.state of a guard, class 3747 */
enum GuardState {
    GUARD_STANDS = 1,
    GUARD_ENDS_PATROL = 2,
    GUARD_WALKS = 3, /* up and down walk_path */
    GUARD_WAITS_AT_PATH_END = 4,
    GUARD_RPS_AGAIN = 5, /* nobody won */
    GUARD_RPS_SHOWS_HAND = 6,
    GUARD_RPS_ENDS_ROUND = 7, /* it is glad or not */
    GUARD_RPS_SHAKES_HAND = 8,
    GUARD_LOOKS_AROUND = 9,
    GUARD_FOLLOWS_SHIELD = 10,
    GUARD_CHARGES = 11,
    GUARD_WAITS_BEHIND_SHIELD = 13, /* it cannot shoot past it */
    GUARD_FOLLOWS_ATTACK_PATH = 14,
    GUARD_RUNS_TO_ATTACK_POINT = 15,
    GUARD_PATROLS = 16,
    GUARD_KNEELS = 18,
    GUARD_WAITS_KNEELING = 19, /* until nothing is in the way */
    GUARD_SHOOTS_KNEELING = 20,
    GUARD_WAITS_TO_SHOOT = 21, /* for 121 frames and until nothing is in the way */
    GUARD_SHOOTS = 22,
    GUARD_RUNS_TO_WARN_POINT = 23,
    GUARD_ENDS_SHOTS = 24, /* picks what comes next */
    GUARD_SHOOTS_FROM_VEHICLE = 25,
    GUARD_HIDDEN = 27,
    GUARD_FOLLOWS_LEAVE_PATH = 28,
    GUARD_RUNS_BACK = 29 /* to start_position */
};

/*
 * Moby class 3747 (0xEA3), a guard: guard_update, guard_init_check. Areas, paths and points are numbers in the
 * tables of the level, mobys are places in the moby table; -1 is none.
 */
typedef struct GuardVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 unk_210[0x20];
    /* 0x230 */ s32 near_area; /* it attacks what is in here, or within near_range */
    /* 0x234 */ s32 far_area; /* once it fights it goes on while the target is in here */
    /* 0x238 */ f32 near_range;
    /* 0x23C */ f32 far_range;
    /* 0x240 */ s32 alert_timer;
    /* 0x244 */ s32 voice_delay; /* a timer that nothing here reads */
    /* 0x248 */ s32 start_delay; /* frames until it attacks */
    /* 0x24C */ s32 alarmed; /* another guard of its group was hit */
    /* 0x250 */ s32 target_near;
    /* 0x254 */ s32 target_far;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 attack_point; /* it runs here before it shoots */
    /* 0x260 */ s32 warn_area;
    /* 0x264 */ s32 target_in_warn_area;
    /* 0x268 */ s32 warn_point; /* where it runs when the target is in warn_area (assumed) */
    /* 0x26C */ s32 has_noticed;
    /* 0x270 */ s32 patrol_path; /* it goes along this one when the target is in patrol_area */
    /* 0x274 */ s32 patrol_area;
    /* 0x278 */ s32 target_in_patrol_area;
    /* 0x27C */ s32 patrols;
    /* 0x280 */ s32 shoots_kneeling; /* it fights with other animations (assumed) */
    /* 0x284 */ s32 min_shots;
    /* 0x288 */ s32 shots_to_fire; /* in this round */
    /* 0x28C */ s32 shots_fired;
    /* 0x290 */ s32 attack_path; /* it follows this one before it shoots, once */
    /* 0x294 */ s32 is_hidden; /* until hiding_moby is destroyed */
    /* 0x298 */ s32 hiding_moby;
    /* 0x29C */ s32 leave_path; /* from its hiding place */
    /* 0x2A0 */ s32 on_curved_ground; /* gravity pulls to a centre, as on a small planet */
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 on_vehicle; /* it falls to its death from a greater height (assumed) */
    /* 0x2AC */ s32 vehicle_moby; /* it starts when the guard sees the target */
    /* 0x2B0 */ s32 walk_path; /* it walks up and down this one while it is calm */
    /* 0x2B4 */ s32 leave_area; /* a target in here makes it leave its hiding place */
    /* 0x2B8 */ s32 target_in_leave_area;
    /* 0x2BC */ s32 follows_shield; /* it walks behind shield_moby (assumed) */
    /* 0x2C0 */ s32 shield_path;
    /* 0x2C4 */ s32 plays_rps;
    /* 0x2C8 */ s32 rps_opponent;
    /* 0x2CC */ s32 rps_hand; /* RPS_HAND_* */
    /* 0x2D0 */ s32 starts_absent; /* not there until it is called */
    /* 0x2D4 */ s32 shield_moby;
    /* 0x2D8 */ s32 charges; /* it runs at the target when the shield is gone */
    /* 0x2DC */ f32 charge_angle; /* in degrees, how far beside the target */
    /* 0x2E0 */ JointTurn head_turn;
    /* 0x360 */ s32 called_mobys[2]; /* they go to state 4 when it leaves for attack_point */
    /* 0x368 */ s32 returns; /* it goes back to start_position when it is far from it */
    /* 0x36C */ s32 area_path; /* it stays in here when a hit throws it */
    /* 0x370 */ f32 start_position[4];
} GuardVars;

/* Moby class 3748 (0xEA4), the guard with a weapon of its own moby: guard_alt_update, guard_alt_init_check. */
typedef struct GuardAltVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 unk_210[0x20];
    /* 0x230 */ s32 near_area;
    /* 0x234 */ s32 far_area;
    /* 0x238 */ f32 near_range;
    /* 0x23C */ f32 far_range;
    /* 0x240 */ s32 alert_timer;
    /* 0x244 */ s32 voice_delay;
    /* 0x248 */ s32 start_delay;
    /* 0x24C */ s32 alarmed;
    /* 0x250 */ s32 target_near;
    /* 0x254 */ s32 target_far;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ Moby *weapon; /* class 3753 (0xEA9), on its joint 0 */
    /* 0x260 */ s32 idle_kind; /* what it does while it is calm: 0, 1 or 2 */
    /* 0x264 */ s32 linked_moby;
    /* 0x268 */ s32 attack_point;
    /* 0x26C */ s32 shots_fired;
    /* 0x270 */ s32 min_shots;
    /* 0x274 */ s32 shots_to_fire;
    /* 0x278 */ s32 patrol_path;
    /* 0x27C */ s32 patrol_area;
    /* 0x280 */ s32 target_in_patrol_area;
    /* 0x284 */ s32 patrols;
    /* 0x288 */ s32 has_noticed;
    /* 0x28C */ s32 starts_in_behavior_4;
    /* 0x290 */ s32 shoots_kneeling;
    /* 0x294 */ s32 attack_path;
    /* 0x298 */ s32 is_hidden;
    /* 0x29C */ s32 hiding_moby;
    /* 0x2A0 */ s32 leave_path;
    /* 0x2A4 */ s32 on_curved_ground;
    /* 0x2A8 */ s32 on_vehicle;
    /* 0x2AC */ s32 vehicle_moby;
    /* 0x2B0 */ s32 walk_path;
    /* 0x2B4 */ s32 leave_area;
    /* 0x2B8 */ s32 target_in_leave_area;
    /* 0x2BC */ s32 plays_rps;
    /* 0x2C0 */ s32 rps_opponent;
    /* 0x2C4 */ s32 rps_hand;
    /* 0x2C8 */ s32 starts_absent;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ JointTurn head_turn;
    /* 0x350 */ s32 called_mobys[2];
    /* 0x358 */ s32 returns;
    /* 0x35C */ s32 area_path;
    /* 0x360 */ f32 start_position[4];
} GuardAltVars;

typedef char GuardVarsSizeCheck[(sizeof(GuardVars) == 0x380 && sizeof(GuardAltVars) == 0x370) ? 1 : -1];

#endif /* PVARS_GUARD_H */
