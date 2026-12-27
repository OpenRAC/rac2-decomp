#ifndef PVARS_TRIBE_FIGHTER_H
#define PVARS_TRIBE_FIGHTER_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum TribeFighterBehavior {
    TRIBE_FIGHTER_IS_CALM = 0,
    TRIBE_FIGHTER_IS_ALERT = 1, /* until attack_delay has run out */
    TRIBE_FIGHTER_FIGHTS = 2,
    TRIBE_FIGHTER_WARNS = 3,
    TRIBE_FIGHTER_WAS_HIT = 4,
    TRIBE_FIGHTER_RIDES = 5,
    TRIBE_FIGHTER_FALLS_OFF = 6,
    TRIBE_FIGHTER_IS_FLYING = 7,
    TRIBE_FIGHTER_SEES_GRIND = 8 /* the player rides a rail */
};

/* Moby.state */
enum TribeFighterState {
    TRIBE_FIGHTER_SITS = 1,
    TRIBE_FIGHTER_JUMPS_OFF = 2,
    TRIBE_FIGHTER_IS_THROWN_OFF = 3,
    TRIBE_FIGHTER_TALKS = 5, /* with the one next to it */
    TRIBE_FIGHTER_STARTS_PATH = 6,
    TRIBE_FIGHTER_FOLLOWS_RIDE_PATH = 7,
    TRIBE_FIGHTER_ENDS_PATH = 8,
    TRIBE_FIGHTER_TURNS_TO_GROUP = 10,
    TRIBE_FIGHTER_FOLLOWS_ENTER_PATH = 11,
    TRIBE_FIGHTER_PAUSES = 12,
    TRIBE_FIGHTER_STANDS = 14,
    TRIBE_FIGHTER_WANDERS = 15,
    TRIBE_FIGHTER_ENDS_WANDER = 16,
    TRIBE_FIGHTER_FOLLOWS_EXIT_PATH = 17,
    TRIBE_FIGHTER_PAUSES_ON_EXIT_PATH = 18,
    TRIBE_FIGHTER_TAUNTS = 19,
    TRIBE_FIGHTER_WATCHES = 20,
    TRIBE_FIGHTER_COMES_CLOSER = 21,
    TRIBE_FIGHTER_CHARGES = 22,
    TRIBE_FIGHTER_CHASES = 23,
    TRIBE_FIGHTER_RUNS_TO_POST = 24,
    TRIBE_FIGHTER_RUNS_TO_FLYER = 25,
    TRIBE_FIGHTER_FOLLOWS_ESCAPE_PATH = 26,
    TRIBE_FIGHTER_CHARGES_SHOT = 27,
    TRIBE_FIGHTER_SHOOTS = 28,
    TRIBE_FIGHTER_HITS = 29, /* the player is close */
    TRIBE_FIGHTER_RECOVERS = 30,
    TRIBE_FIGHTER_RISES = 32,
    TRIBE_FIGHTER_HOVERS = 33,
    TRIBE_FIGHTER_FLIES = 34
};

/*
 * Class 3318.
 * Its update: tribe_fighter_update.
 */
typedef struct TribeFighterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 target[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ BreakableParts parts;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ s32 far_zone;
    /* 0x254 */ s32 near_zone;
    /* 0x258 */ f32 pos_override;
    /* 0x25C */ f32 near_distance;
    /* 0x260 */ s16 attack_delay;
    /* 0x262 */ u8 pad_262[0x2];
    /* 0x264 */ s16 zone;
    /* 0x266 */ s16 was_hit;
    /* 0x268 */ struct Moby *zone_target;
    /* 0x26C */ s32 is_startled;
    /* 0x270 */ s32 linked_moby;
    /* 0x274 */ struct Moby *mount;
    /* 0x278 */ Moby *child_278;
    /* 0x27C */ f32 brake;
    /* 0x280 */ Moby *child_280;
    /* 0x284 */ s32 escape_path;
    /* 0x288 */ s32 start_path;
    /* 0x28C */ f32 shot_damage;
    /* 0x290 */ s32 has_shot;
    /* 0x294 */ s32 mood;
    /* 0x298 */ f32 margin;
    /* 0x29C */ Moby *child_29C;
    /* 0x2A0 */ JointTurn joint4_turn;
    /* 0x320 */ u8 route_nodes[0x200];
    /* 0x520 */ s32 collision;
    /* 0x524 */ s32 route_goal;
    /* 0x528 */ s32 has_route;
    /* 0x52C */ u8 pad_52C[0x4];
    /* 0x530 */ s32 route_node;
    /* 0x534 */ s32 route_next;
    /* 0x538 */ f32 walk_speed;
    /* 0x53C */ s32 stuck_frames;
    /* 0x540 */ s32 partner_kind;
    /* 0x544 */ s32 linked_moby_2;
    /* 0x548 */ s32 linked_moby_3;
    /* 0x54C */ s32 enter_path;
    /* 0x550 */ f32 mount_velocity;
    /* 0x554 */ f32 ride_height;
    /* 0x558 */ s32 ride_path;
    /* 0x55C */ struct Moby *partner;
    /* 0x560 */ s32 bump_count;
    /* 0x564 */ s32 route_path;
    /* 0x568 */ s32 route_point;
    /* 0x56C */ s32 exit_path;
    /* 0x570 */ s32 is_on_platform;
    /* 0x574 */ f32 beam_frames;
    /* 0x578 */ s32 unk_578;
    /* 0x57C */ s32 home_cuboid;
    /* 0x580 */ f32 beam_start[4];
    /* 0x590 */ u8 pad_590[0x10];
    /* 0x5A0 */ f32 beam_step[4];
    /* 0x5B0 */ s32 unk_5B0;
    /* 0x5B4 */ s32 is_beam_on;
    /* 0x5B8 */ s32 reaction_path;
    /* 0x5BC */ u8 pad_5BC[0x4];
} TribeFighterVars;

typedef char TribeFighterVarsSizeCheck[(sizeof(TribeFighterVars) == 0x5C0) ? 1 : -1];

#endif /* PVARS_TRIBE_FIGHTER_H */
