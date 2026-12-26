#ifndef PVARS_SNAPPER_H
#define PVARS_SNAPPER_H

#include "structs/moby_blocks.h"

/*
 * Class 3019 (MOBY_CLASS_TWO_HEADED_SMOLGIAN_SNAPPER).
 * Its update: snapper_update.
 */
typedef struct SnapperVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ u8 pad_200[0x40];
    /* 0x240 */ AimTarget aim;
    /* 0x260 */ BreakableParts parts;
    /* 0x274 */ u8 pad_274[0xC];
    /* 0x280 */ u8 route_nodes[0x400];
    /* 0x680 */ u8 pad_680[0x4];
    /* 0x684 */ s32 path;
    /* 0x688 */ u8 pad_688[0x14];
    /* 0x69C */ s16 ride_delay;
    /* 0x69E */ s16 is_ridden;
    /* 0x6A0 */ u8 pad_6A0[0x18];
    /* 0x6B8 */ s32 platform_index;
    /* 0x6BC */ u8 pad_6BC[0x4];
    /* 0x6C0 */ f32 last_position[4];
    /* 0x6D0 */ u8 pad_6D0[0xC];
    /* 0x6DC */ s32 leader_index;
    /* 0x6E0 */ u8 pad_6E0[0x20];
    /* 0x700 */ f32 hit_damage;
    /* 0x704 */ s32 bite_delay;
    /* 0x708 */ s32 attack_delay;
    /* 0x70C */ u8 pad_70C[0x4];
    /* 0x710 */ f32 goal[4];
    /* 0x720 */ void *group_leader;
    /* 0x724 */ u8 pad_724[0xC];
    /* 0x730 */ s32 is_awake;
    /* 0x734 */ u8 pad_734[0x4];
    /* 0x738 */ s32 stuck_frames;
    /* 0x73C */ u8 pad_73C[0xC];
    /* 0x748 */ void *group_state;
    /* 0x74C */ void *nearest;
    /* 0x750 */ s32 route_start;
    /* 0x754 */ s32 route_next;
    /* 0x758 */ s32 route_node;
    /* 0x75C */ u8 pad_75C[0x194];
} SnapperVars;

typedef char SnapperVarsSizeCheck[(sizeof(SnapperVars) == 0x8F0) ? 1 : -1];

#endif /* PVARS_SNAPPER_H */
