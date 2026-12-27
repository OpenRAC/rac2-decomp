#ifndef PVARS_TROOPER_H
#define PVARS_TROOPER_H

#include "structs/moby_blocks.h"

/*
 * A Megacorp trooper is four mobys: the legs (MOBY_CLASS_MEGACORP_TROOPER_LEGS), which think and walk, the torso
 * (MOBY_CLASS_MEGACORP_TROOPER_TORSO), which turns to the hero, and two arms (class 3430), which shoot.
 * The ones on Todano (legs 3889, torso 4427) are older copies of the same code.
 */

/* Moby.behavior of the legs */
enum TrooperBehavior {
    TROOPER_STARTS = 0,
    TROOPER_SLEEPS = 1, /* until it sees the hero or is hit */
    TROOPER_WAKES = 2, /* after wake_delay */
    TROOPER_COMES = 3, /* along its first path */
    TROOPER_GOES_HOME = 4,
    TROOPER_FIGHTS = 5,
    TROOPER_LOOKS_AROUND = 6, /* it lost the hero */
    TROOPER_BEHAVIOR_7 = 7,
    TROOPER_IS_BLIND = 8, /* the torso lost its head and turns round and round (assumed) */
    TROOPER_IS_HIT = 9
};

/* Moby.state of the legs */
enum TrooperState {
    TROOPER_JUMPS = 2,
    TROOPER_FOLLOWS_PATH = 3,
    TROOPER_TURNS_TO_PATH = 4,
    TROOPER_STANDS = 5,
    TROOPER_CHOOSES = 6, /* enemy_choose_next_action */
    TROOPER_ENDS_PATH = 7,
    TROOPER_TURNS_TO_HERO = 8,
    TROOPER_WAITS_FOR_SHOT = 9,
    TROOPER_AIMS = 10,
    TROOPER_SHOOTS = 11,
    TROOPER_REACTS = 12,
    TROOPER_SHOOTS_WILDLY = 13,
    TROOPER_KNOCKED = 14,
    TROOPER_EXPLODES = 15,
    TROOPER_RIDES = 16 /* it stands on something that moves (assumed) */
};

/* TrooperVars.wake_flags */
#define TROOPER_WAITS_FOR_WAKE 1 /* another moby has to wake it */
#define TROOPER_WOKEN 2

/* TrooperVars.command (enemy_process_activation) */
#define TROOPER_SHOW 1
#define TROOPER_HIDE -1
#define TROOPER_HIDE_ONCE -2

/* The legs: trooper_legs_update, trooper_legs_init. Paths are numbers in the table of the level, -1: none. */
typedef struct TrooperVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info; /* copied to the torso after each hit */
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ JointTurn torso_turn;
    /* 0x290 */ BreakableParts parts;
    /* 0x2A4 */ u8 unk_2A4[0xC];
    /* 0x2B0 */ s32 entry_path; /* it comes along this one, once */
    /* 0x2B4 */ s32 start_path;
    /* 0x2B8 */ s32 fight_path;
    /* 0x2BC */ s32 after_entry_path;
    /* 0x2C0 */ s32 woken_path;
    /* 0x2C4 */ u8 unk_2C4[8];
    /* 0x2CC */ s32 max_shooters; /* so many of its group may shoot at the same time */
    /* 0x2D0 */ s32 sleep_area; /* it sees the hero in here while it sleeps */
    /* 0x2D4 */ s32 awake_area; /* and in here afterwards */
    /* 0x2D8 */ s32 area; /* the one of the two that counts now */
    /* 0x2DC */ s32 path; /* that it follows now */
    /* 0x2E0 */ s16 alert_timer; /* frames until it forgets the hero */
    /* 0x2E2 */ s16 attack_delay;
    /* 0x2E4 */ s16 shot_timer;
    /* 0x2E6 */ s16 rest_timer; /* frames until it may shoot from afar again */
    /* 0x2E8 */ s16 look_timer;
    /* 0x2EA */ u8 was_woken; /* alert_timer starts again when it is short */
    /* 0x2EB */ u8 is_counted;
    /* 0x2EC */ f32 torso_yaw; /* where the torso turns to */
    /* 0x2F0 */ Moby *arms[2]; /* class 3430 */
    /* 0x2F8 */ Moby *torso;
    /* 0x2FC */ f32 torso_turn_velocity;
    /* 0x300 */ s16 wake_delay;
    /* 0x302 */ u8 wake_flags; /* TROOPER_WAITS_FOR_WAKE, TROOPER_WOKEN */
    /* 0x303 */ u8 keeps_moving; /* it goes on along its path instead of waiting for a shot */
    /* 0x304 */ s32 *shooters; /* how many of its group shoot now */
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ u8 checks_other_arm; /* which arm looks for the hero */
    /* 0x30D */ u8 shoots_up; /* a wall is in the way, so it aims higher (assumed) */
    /* 0x30E */ u8 leaves_entry; /* at the end of entry_path it walks on (assumed) */
    /* 0x30F */ u8 is_blind; /* the torso lost part 7 */
    /* 0x310 */ f32 hit_height; /* goes to HitReaction.radius */
    /* 0x314 */ s32 show_area; /* it is there only while the hero is in here, -1: always */
    /* 0x318 */ u8 unk_318[4];
    /* 0x31C */ s8 command; /* TROOPER_HIDE, TROOPER_SHOW, 0: none */
    /* 0x31D */ u8 hidden;
    /* 0x31E */ u8 update_dist; /* goes to Moby.update_dist, 0: none */
    /* 0x31F */ u8 starts_unseen; /* it is not drawn until it wakes */
    /* 0x320 */ JointTurn arm_turns[2];
    /* 0x420 */ s32 squad; /* 0: none */
    /* 0x424 */ s32 squad_id;
    /* 0x428 */ s32 ride_state; /* 0: it does not ride, 2: it stands on the thing */
    /* 0x42C */ s32 min_squad; /* it stays hidden until so many of its squad are awake */
    /* 0x430 */ union {
        JointTurn torso_joint; /* a joint of the torso (assumed) */
        struct {
            u8 unk_00[0x70];
            Moby *tinter; /* the trooper gets its own colour back when this one is gone (assumed) */
        } todano; /* class 3889 */
    } more;
    /* 0x4B0 */ s32 waits_for_moby; /* it sleeps until this place of the moby table is free, -1: none */
    /* 0x4B4 */ f32 turn_velocity;
    /* 0x4B8 */ f32 step_velocity;
    /* 0x4BC */ f32 shoot_range;
    /* 0x4C0 */ s32 shoots_on_entry; /* it shoots while it comes along entry_path */
    /* 0x4C4 */ u8 unk_4C4[0xC];
} TrooperVars;

/* The torso */
typedef struct TrooperTorsoVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ BreakableParts parts;
    /* 0x64 */ u8 unk_64[0xC];
    /* 0x70 */ Moby *legs;
} TrooperTorsoVars;

typedef char TrooperVarsSizeCheck[(sizeof(TrooperVars) == 0x4D0) ? 1 : -1];

#endif /* PVARS_TROOPER_H */
