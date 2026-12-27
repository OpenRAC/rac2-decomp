#ifndef PVARS_WANDERING_H
#define PVARS_WANDERING_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum WanderingBehavior {
    WANDERING_IS_CALM = 0,
    WANDERING_IS_ALERT = 1, /* until call_delay has run out */
    WANDERING_FIGHTS = 2,
    WANDERING_WAS_HIT = 3
};

/* Moby.state */
enum WanderingState {
    WANDERING_STANDS = 1,
    WANDERING_WANDERS = 2,
    WANDERING_PICKS_NEXT = 3,
    WANDERING_BACKS_AWAY = 4,
    WANDERING_WANDERS_ALERT = 5,
    WANDERING_LOOKS_AROUND = 6,
    WANDERING_TURNS_AROUND = 7,
    WANDERING_NOTICES = 8,
    WANDERING_CHASES = 9,
    WANDERING_HITS = 10
};

/*
 * Class 3472.
 * Its update: dobbo_wandering_update.
 */
typedef struct WanderingVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ BreakableParts parts;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 aim_target;
    /* 0x234 */ s32 path;
    /* 0x238 */ f32 max_distance;
    /* 0x23C */ u8 pad_23C[0x44];
    /* 0x280 */ JointTurn head_turn;
    /* 0x300 */ f32 target[4];
    /* 0x310 */ f32 step_x;
    /* 0x314 */ f32 step_y;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0x14];
    /* 0x330 */ s16 call_delay;
    /* 0x332 */ s16 idle_frames;
    /* 0x334 */ s16 sees_target;
    /* 0x336 */ s16 was_hit;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ f32 turn_speed;
    /* 0x340 */ f32 hit_angle;
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ f32 angle;
    /* 0x34C */ f32 wave;
    /* 0x350 */ s32 last_frame;
    /* 0x354 */ u8 pad_354[0x8];
    /* 0x35C */ s32 timer;
    /* 0x360 */ JointTurn neck_turn;
} WanderingVars;

typedef char WanderingVarsSizeCheck[(sizeof(WanderingVars) == 0x3E0) ? 1 : -1];

#endif /* PVARS_WANDERING_H */
