#ifndef PVARS_JOBA_TRIBESMAN_H
#define PVARS_JOBA_TRIBESMAN_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 3317 (MOBY_CLASS_JOBA_TRIBESMAN).
 * Its update: tribesman_update_l11.
 */
typedef struct JobaTribesmanVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 goal[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 effect_size;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ BreakableParts parts;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ s32 zone_distance;
    /* 0x254 */ s32 zone_distance_2;
    /* 0x258 */ f32 near_distance;
    /* 0x25C */ f32 far_distance;
    /* 0x260 */ s16 attack_delay;
    /* 0x262 */ u8 pad_262[0x2];
    /* 0x264 */ u16 zone;
    /* 0x266 */ s16 was_hit;
    /* 0x268 */ struct Moby *zone_target;
    /* 0x26C */ s32 can_attack;
    /* 0x270 */ s32 linked_moby;
    /* 0x274 */ struct Moby *mount;
    /* 0x278 */ Moby *child_278;
    /* 0x27C */ f32 brake;
    /* 0x280 */ Moby *child_280;
    /* 0x284 */ s32 escape_path;
    /* 0x288 */ s32 area;
    /* 0x28C */ f32 touch_damage;
    /* 0x290 */ s32 damage_taken;
    /* 0x294 */ s32 mood;
    /* 0x298 */ f32 angle_298;
    /* 0x29C */ Moby *child_29C;
    /* 0x2A0 */ JointTurn joint4_turn;
    /* 0x320 */ u8 route_nodes[0x200];
    /* 0x520 */ s32 node_index;
    /* 0x524 */ s32 route;
    /* 0x528 */ s32 has_route;
    /* 0x52C */ u8 pad_52C[0x4];
    /* 0x530 */ s32 route_node;
    /* 0x534 */ s32 route_next;
    /* 0x538 */ f32 walk_speed;
    /* 0x53C */ s32 stuck_frames;
    /* 0x540 */ s32 seat;
    /* 0x544 */ s32 linked_moby_2;
    /* 0x548 */ s32 linked_moby_3;
    /* 0x54C */ s32 enter_path;
    /* 0x550 */ f32 mount_velocity;
    /* 0x554 */ f32 ride_height;
    /* 0x558 */ s32 start_path;
    /* 0x55C */ Moby *target;
    /* 0x560 */ s32 start_path_count;
    /* 0x564 */ s32 route_path;
    /* 0x568 */ s32 route_point;
    /* 0x56C */ s32 exit_path;
    /* 0x570 */ s32 is_walking_route;
    /* 0x574 */ s32 goal_path;
    /* 0x578 */ s32 is_jumping;
    /* 0x57C */ s32 reaction_area;
    /* 0x580 */ s32 mount_index;
    /* 0x584 */ s32 is_mounted;
    /* 0x588 */ s32 is_leaving;
    /* 0x58C */ s32 has_left;
} JobaTribesmanVars;

typedef char JobaTribesmanVarsSizeCheck[(sizeof(JobaTribesmanVars) == 0x590) ? 1 : -1];

#endif /* PVARS_JOBA_TRIBESMAN_H */
