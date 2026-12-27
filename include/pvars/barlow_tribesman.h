#ifndef PVARS_BARLOW_TRIBESMAN_H
#define PVARS_BARLOW_TRIBESMAN_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum BarlowTribesmanBehavior {
    BARLOW_TRIBESMAN_IS_CALM = 0,
    BARLOW_TRIBESMAN_IS_ALERT = 1, /* until attack_delay has run out */
    BARLOW_TRIBESMAN_FIGHTS = 2,
    BARLOW_TRIBESMAN_WARNS = 3,
    BARLOW_TRIBESMAN_WAS_HIT = 4,
    BARLOW_TRIBESMAN_RIDES = 5,
    BARLOW_TRIBESMAN_FALLS_OFF = 6
};

/* Moby.state */
enum BarlowTribesmanState {
    BARLOW_TRIBESMAN_SITS = 1,
    BARLOW_TRIBESMAN_JUMPS_OFF = 2,
    BARLOW_TRIBESMAN_IS_THROWN_OFF = 3,
    BARLOW_TRIBESMAN_ROAMS = 4,
    BARLOW_TRIBESMAN_TALKS = 5, /* with the one next to it */
    BARLOW_TRIBESMAN_STARTS_PATH = 6,
    BARLOW_TRIBESMAN_FOLLOWS_START_PATH = 7,
    BARLOW_TRIBESMAN_ENDS_PATH = 9,
    BARLOW_TRIBESMAN_TURNS_TO_GROUP = 11,
    BARLOW_TRIBESMAN_STANDS = 12,
    BARLOW_TRIBESMAN_WANDERS = 13,
    BARLOW_TRIBESMAN_ENDS_WANDER = 14,
    BARLOW_TRIBESMAN_FOLLOWS_WANDER_PATH = 15,
    BARLOW_TRIBESMAN_PAUSES = 16,
    BARLOW_TRIBESMAN_TAUNTS = 17,
    BARLOW_TRIBESMAN_WATCHES = 18,
    BARLOW_TRIBESMAN_COMES_CLOSER = 19,
    BARLOW_TRIBESMAN_CHARGES = 20,
    BARLOW_TRIBESMAN_CHASES = 21,
    BARLOW_TRIBESMAN_FOLLOWS_ESCAPE_PATH = 22,
    BARLOW_TRIBESMAN_HITS = 23,
    BARLOW_TRIBESMAN_RECOVERS = 24
};

/*
 * Class 4088 (MOBY_CLASS_TRIBESMAN).
 * Its update: tribesman_update_l04.
 */
typedef struct BarlowTribesmanVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 wander[4];
    /* 0x120 */ f32 body_scale;
    /* 0x124 */ f32 wander_speed;
    /* 0x128 */ u8 pad_128[0x4];
    /* 0x12C */ f32 effect_size;
    /* 0x130 */ f32 effect_frames;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ void *near_target;
    /* 0x254 */ void *far_target;
    /* 0x258 */ s32 sees_near;
    /* 0x25C */ s32 sees_far;
    /* 0x260 */ s32 zone_distance;
    /* 0x264 */ s32 zone_distance_2;
    /* 0x268 */ f32 near_distance;
    /* 0x26C */ f32 far_distance;
    /* 0x270 */ s16 attack_delay;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 zone;
    /* 0x276 */ s16 was_hit;
    /* 0x278 */ struct Moby *zone_target;
    /* 0x27C */ s32 can_attack;
    /* 0x280 */ s32 partner;
    /* 0x284 */ struct Moby *linked;
    /* 0x288 */ Moby *child_288;
    /* 0x28C */ f32 brake;
    /* 0x290 */ Moby *child_290;
    /* 0x294 */ s32 timer;
    /* 0x298 */ f32 target_effect_size;
    /* 0x29C */ s32 escape_path;
    /* 0x2A0 */ s32 damage_taken;
    /* 0x2A4 */ s32 leads_attack;
    /* 0x2A8 */ f32 margin;
    /* 0x2AC */ Moby *child_2AC;
    /* 0x2B0 */ s32 timer_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 area;
    /* 0x2BC */ f32 touch_damage;
    /* 0x2C0 */ JointTurn joint_turn;
    /* 0x340 */ u8 route_nodes[0x200];
    /* 0x540 */ s32 collision;
    /* 0x544 */ s32 route;
    /* 0x548 */ s32 uses_route;
    /* 0x54C */ u8 pad_54C[0x4];
    /* 0x550 */ s32 route_node;
    /* 0x554 */ s32 route_next;
    /* 0x558 */ f32 walk_speed;
    /* 0x55C */ s32 stuck_frames;
    /* 0x560 */ s32 is_rider;
    /* 0x564 */ s32 seat;
    /* 0x568 */ s32 mount_index;
    /* 0x56C */ struct Moby *mount;
    /* 0x570 */ s32 start_path;
    /* 0x574 */ s32 start_path_count;
    /* 0x578 */ s32 wander_path;
    /* 0x57C */ u8 pad_57C[0x4];
} BarlowTribesmanVars;

typedef char BarlowTribesmanVarsSizeCheck[(sizeof(BarlowTribesmanVars) == 0x580) ? 1 : -1];

#endif /* PVARS_BARLOW_TRIBESMAN_H */
