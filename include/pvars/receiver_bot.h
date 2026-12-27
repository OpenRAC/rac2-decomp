#ifndef PVARS_RECEIVER_BOT_H
#define PVARS_RECEIVER_BOT_H

#include "structs/moby_blocks.h"

/* Moby.behavior: what it wants; Moby.state is what it does for that. */
enum ReceiverBotBehavior {
    RECEIVER_BOT_LIES = 1, /* its animation stands still */
    RECEIVER_BOT_SLEEPS = 2, /* until it sees the hero or another one wakes it */
    RECEIVER_BOT_WAKES = 3,
    RECEIVER_BOT_JUMPS = 4, /* to one of jump_points */
    RECEIVER_BOT_COMES = 5, /* along entry_path */
    RECEIVER_BOT_FIGHTS = 6,
    RECEIVER_BOT_IS_TAKEN = 7, /* the hero's view flies into it */
    RECEIVER_BOT_IS_CONTROLLED = 8, /* the hero is in it */
    RECEIVER_BOT_IS_HIT = 9,
    RECEIVER_BOT_ENDS = 10,
    RECEIVER_BOT_IS_CARRIED = 11, /* by carrier_slot, which is still closed */
    RECEIVER_BOT_LEAVES_CARRIER = 12,
    RECEIVER_BOT_STEPS_OUT = 13,
    RECEIVER_BOT_GROWS = 14 /* it appears from nothing */
};

/* Moby.state */
enum ReceiverBotState {
    RECEIVER_BOT_TURNS = 1,
    RECEIVER_BOT_STANDS = 2,
    RECEIVER_BOT_NOTICES = 3, /* it turns to the hero */
    RECEIVER_BOT_MOVES = 4,
    RECEIVER_BOT_IN_JUMP = 5,
    RECEIVER_BOT_ATTACKS = 6,
    RECEIVER_BOT_UNDER_CONTROL = 7,
    RECEIVER_BOT_GOES = 11, /* it is removed, or put back asleep */
    RECEIVER_BOT_EXPLODES = 12 /* and goes */
};

/* The walkers that shooter_init sets up: the receiver bot and its two relatives, classes 3776 and 3796. */

typedef struct ReceiverBotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ WanderState wander;
    /* 0x220 */ AimTarget aim;
    /* 0x240 */ JointTurn head_turn;
    /* 0x2C0 */ JointTurn cheat_turn; /* only takes the scale of the big head cheat (assumed) */
    /* 0x340 */ u8 pad_340[0x20];
    /* 0x360 */ s32 sight_area; /* paths and areas are numbers in the tables of the level, -1: none */
    /* 0x364 */ s32 alert_sight_area;
    /* 0x368 */ s32 jump_points; /* where it may come down */
    /* 0x36C */ s32 start_path;
    /* 0x370 */ s32 entry_path;
    /* 0x374 */ s32 fight_path;
    /* 0x378 */ s32 wake_path; /* it follows this one when a spawner wakes it */
    /* 0x37C */ s32 sight_area_now;
    /* 0x380 */ s32 walk_area;
    /* 0x384 */ s32 alert_walk_area;
    /* 0x388 */ s32 *unk_388; /* a timer */
    /* 0x38C */ s32 path; /* that it follows now */
    /* 0x390 */ s16 alert_timer;
    /* 0x392 */ s16 state_timer;
    /* 0x394 */ s16 attack_frames; /* counts up; from 0 in each burst of shots */
    /* 0x396 */ s16 take_over_timer; /* also the time to its next attack; while the hero's view flies into the bot */
    /* 0x398 */ u8 notice_delay;
    /* 0x399 */ u8 wake_flags; /* 1: it waits, 2: it has been woken */
    /* 0x39A */ u8 was_hit;
    /* 0x39B */ u8 part_kind;
    /* 0x39C */ u8 is_linked;
    /* 0x39D */ u8 shots_left; /* in this burst */
    /* 0x39E */ u8 unk_39E;
    /* 0x39F */ u8 has_new_limits; /* its speeds go to the controller */
    /* 0x3A0 */ f32 stop_distance;
    /* 0x3A4 */ s32 jump_area;
    /* 0x3A8 */ s32 *jump_delay; /* shared by its group */
    /* 0x3AC */ s32 *jumper_count; /* how many of its group are up */
    /* 0x3B0 */ u8 has_jump_slot; /* (assumed) */
    /* 0x3B1 */ u8 spawn_kind;
    /* 0x3B2 */ u8 target_was_bot;
    /* 0x3B3 */ u8 target_is_bot;
    /* 0x3B4 */ s32 carrier_slot; /* place in the moby table of what brings it (class 4429), -1: none */
    /* 0x3B8 */ f32 camera_speed;
    /* 0x3BC */ s16 time_left; /* (assumed) */
    /* 0x3BE */ s16 time_limit; /* (assumed) */
    /* 0x3C0 */ f32 speed; /* metres and degrees per second */
    /* 0x3C4 */ f32 accel;
    /* 0x3C8 */ f32 attack_speed;
    /* 0x3CC */ f32 attack_accel;
    /* 0x3D0 */ f32 turn_speed;
    /* 0x3D4 */ f32 turn_accel;
    /* 0x3D8 */ f32 attack_turn_speed;
    /* 0x3DC */ f32 attack_turn_accel;
    /* 0x3E0 */ s32 update_dist; /* goes back to Moby.update_dist */
    /* 0x3E4 */ u8 unk_3E4[0x4];
    /* 0x3E8 */ u8 waits_asleep;
    /* 0x3E9 */ u8 dies_with_mission;
    /* 0x3EA */ u8 is_carried; /* it comes out of carrier_slot */
    /* 0x3EB */ u8 unk_3EB[0x5];
    /* 0x3F0 */ s32 sound; /* its voice in the sound state, -1: none */
    /* 0x3F4 */ u8 pad_3F4[0xC];
} ReceiverBotVars;

typedef char ReceiverBotVarsSizeCheck[(sizeof(ReceiverBotVars) == 0x400) ? 1 : -1];

#endif /* PVARS_RECEIVER_BOT_H */
