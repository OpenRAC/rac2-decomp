#ifndef PVARS_TODANO_PATH_WANDERING_H
#define PVARS_TODANO_PATH_WANDERING_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum TodanoPathWanderingBehavior {
    FLYING_HOOK_IS_FREE = 0,
    FLYING_HOOK_HOLDS_HERO = 1
};

/* Moby.state */
enum TodanoPathWanderingState {
    FLYING_HOOK_HOVERS = 1,
    FLYING_HOOK_FLIES_TO_POINT = 2,
    FLYING_HOOK_FLIES_AWAY = 3,
    FLYING_HOOK_FLIES_AHEAD = 4,
    FLYING_HOOK_CARRIES_HERO = 5,
    FLYING_HOOK_IS_LET_GO = 6,
    FLYING_HOOK_FALLS = 7,
    FLYING_HOOK_IS_GONE = 8
};

/*
 * Class 4457.
 * Its update: path_wandering_enemy_update.
 */
typedef struct TodanoPathWanderingVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ f32 push_velocity[4];
    /* 0x150 */ f32 home[4];
    /* 0x160 */ u8 pad_160[0x18];
    /* 0x178 */ f32 target_distance;
    /* 0x17C */ u8 pad_17C[0x14];
    /* 0x190 */ JointTurn joint_turn;
    /* 0x210 */ u8 pad_210[0x88];
    /* 0x298 */ s32 zone;
    /* 0x29C */ s32 cuboid_index;
    /* 0x2A0 */ f32 bounce_velocity[4];
    /* 0x2B0 */ s32 number;
    /* 0x2B4 */ s32 target;
    /* 0x2B8 */ s32 wait_frames;
    /* 0x2BC */ f32 phase;
    /* 0x2C0 */ s32 timer;
    /* 0x2C4 */ s32 linked_moby;
    /* 0x2C8 */ s32 linked_moby_2;
    /* 0x2CC */ u8 pad_2CC[0x4];
    /* 0x2D0 */ f32 last_position[4];
    /* 0x2E0 */ JointTurn joint2_turn;
    /* 0x360 */ s32 extent;
    /* 0x364 */ u8 pad_364[0xC];
} TodanoPathWanderingVars;

typedef char TodanoPathWanderingVarsSizeCheck[(sizeof(TodanoPathWanderingVars) == 0x370) ? 1 : -1];

#endif /* PVARS_TODANO_PATH_WANDERING_H */
