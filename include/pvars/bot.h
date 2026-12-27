#ifndef PVARS_BOT_H
#define PVARS_BOT_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum BotState {
    BOT_WAITS_TO_BE_FOUND = 1,
    BOT_STANDS = 2,
    BOT_FOLLOWS = 3,
    BOT_WAITS = 4,
    BOT_WALKS_BACK = 5,
    BOT_FACES_HERO = 6, /* when it has done its work, or can't do what is asked */
    BOT_WALKS_TO_GOAL = 7,
    BOT_IS_HIT = 8,
    BOT_CHASES_ENEMY = 9,
    BOT_HITS_ENEMY = 10,
    BOT_LOOKS_FOR_ENEMY = 11,
    BOT_WALKS_TO_WORK = 12,
    BOT_STARTS_WORK = 13,
    BOT_WALKS_TO_BRIDGE_PLACE = 14,
    BOT_BECOMES_BRIDGE = 15,
    BOT_IS_BRIDGE = 16,
    BOT_STOPS_BEING_BRIDGE = 17,
    BOT_WALKS_TO_HAMMER_PLACE = 18,
    BOT_HAMMERS = 19,
    BOT_WALKS_TO_LIFT_PLACE = 20,
    BOT_LIFTS = 21,
    BOT_FALLS = 22 /* thrown out of a container */
};

/* Moby.behavior */
enum BotBehavior {
    BOT_STAYS = 0,
    BOT_FOLLOWS_HERO = 1,
    BOT_ATTACKS = 2,
    BOT_WORKS = 3,
    BOT_MAKES_BRIDGE = 4,
    BOT_USES_HAMMER = 5,
    BOT_USES_LIFT = 6,
    BOT_FLIES = 7, /* takes no commands */
    BOT_DIES = 8
};

/* The walking bots of Endako and Aranos (MOBY_CLASS_BRIDGEBOT and its relatives): bot_update, bot_update_timers_and_path. */

typedef struct BotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ s32 ids[8];
    /* 0x220 */ s32 route; /* a place in the moby table (assumed) */
    /* 0x224 */ u8 unk_224[0x1C];
    /* 0x240 */ JointTurn head_turn;
    /* 0x2C0 */ JointTurn body_turn;
    /* 0x340 */ f32 goal[4];
    /* 0x350 */ u8 unk_350[0x4];
    /* 0x354 */ Moby *leader;
    /* 0x358 */ Moby *work_place; /* the moby that it goes to and works at (assumed) */
    /* 0x35C */ f32 phase;
    /* 0x360 */ s32 side; /* which way it gives room to its group */
    /* 0x364 */ s32 timer_364;
    /* 0x368 */ s32 route_start;
    /* 0x36C */ s32 route_end;
    /* 0x370 */ u8 unk_370[0x4];
    /* 0x374 */ f32 dodge_yaw;
    /* 0x378 */ s32 stamp;
    /* 0x37C */ s32 wait_timer;
    /* 0x380 */ s32 dodge_chance; /* one in so many (assumed) */
    /* 0x384 */ s32 look_time;
    /* 0x388 */ f32 look_yaw;
    /* 0x38C */ f32 look_pitch;
    /* 0x390 */ s32 looks_at_point;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ f32 fall_gravity;
    /* 0x39C */ f32 tilt_velocity;
    /* 0x3A0 */ f32 ground_height;
    /* 0x3A4 */ f32 initial_height;
    /* 0x3A8 */ u8 pad_3A8[0x8];
} BotVars;

typedef char BotVarsSizeCheck[(sizeof(BotVars) == 0x3B0) ? 1 : -1];

#endif /* PVARS_BOT_H */
