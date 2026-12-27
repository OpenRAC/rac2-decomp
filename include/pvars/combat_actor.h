#ifndef PVARS_COMBAT_ACTOR_H
#define PVARS_COMBAT_ACTOR_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum CombatActorBehavior {
    COMBAT_ACTOR_WANDERS = 2,
    COMBAT_ACTOR_STANDS_AND_WATCHES = 3,
    COMBAT_ACTOR_FIGHTS = 4,
    COMBAT_ACTOR_WAS_HIT = 5
};

/* Moby.state */
enum CombatActorState {
    COMBAT_ACTOR_STANDS = 3,
    COMBAT_ACTOR_PAUSES = 5,
    COMBAT_ACTOR_IS_THROWN = 6,
    COMBAT_ACTOR_CHASES = 7,
    COMBAT_ACTOR_HITS = 8,
    COMBAT_ACTOR_CELEBRATES = 9
};

/*
 * Class 2850.
 * Its update: combat_actor_update.
 */
typedef struct CombatActorVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ AimTarget aim;
    /* 0x220 */ JointTurn joint7_turn;
    /* 0x2A0 */ f32 trail_points[4][4];
    /* 0x2E0 */ u8 pad_2E0[0xC0];
    /* 0x3A0 */ f32 trail_rotations[4][4]; /* a matrix from the row of each point on, so they overlap */
    /* 0x3E0 */ u8 pad_3E0[0xC0];
    /* 0x4A0 */ f32 target[4];
    /* 0x4B0 */ struct Moby *aim_moby;
    /* 0x4B4 */ f32 turn_direction;
    /* 0x4B8 */ u8 pad_4B8[0x4];
    /* 0x4BC */ f32 parts_angle;
    /* 0x4C0 */ struct Moby *parts[3];      /* mobys that turn on its joints, 0: none */
    /* 0x4CC */ f32 turn_degrees;           /* that they turn in a frame */
    /* 0x4D0 */ s32 trail_count;            /* points of the trail that are in use, at most 4 */
    /* 0x4D4 */ s32 trail_index;            /* the newest one */
    /* 0x4D8 */ s32 unk_4D8;
    /* 0x4DC */ s32 group_glow_time;
    /* 0x4E0 */ s32 group;
    /* 0x4E4 */ s32 aim_target;
    /* 0x4E8 */ s16 hits_left;
    /* 0x4EA */ s16 is_counted;             /* in the counters of the arena (assumed) */
    /* 0x4EC */ s16 last_state;
    /* 0x4EE */ s16 sub_state;
    /* 0x4F0 */ s16 state_frames;
    /* 0x4F2 */ u8 pad_4F2[0xE];
} CombatActorVars;

typedef char CombatActorVarsSizeCheck[(sizeof(CombatActorVars) == 0x500) ? 1 : -1];

#endif /* PVARS_COMBAT_ACTOR_H */
