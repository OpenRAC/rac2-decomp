#ifndef PVARS_FLYING_CREATURE_H
#define PVARS_FLYING_CREATURE_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum FlyingCreatureBehavior {
    FLYING_CREATURE_IS_CALM = 0,
    FLYING_CREATURE_IS_ALERT = 1,
    FLYING_CREATURE_FIGHTS = 2,
    FLYING_CREATURE_WAS_HIT = 3
};

/* Moby.state */
enum FlyingCreatureState {
    FLYING_CREATURE_SLEEPS = 1,
    FLYING_CREATURE_HOVERS = 2,
    FLYING_CREATURE_HOVERS_ALERT = 3,
    FLYING_CREATURE_WAKES = 4,
    FLYING_CREATURE_CHASES = 5,
    FLYING_CREATURE_HITS = 6
};

/*
 * Class 3214.
 * Its update: creature_update.
 */
typedef struct FlyingCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 pad_214[0xC];
    /* 0x220 */ s16 idle_delay;
    /* 0x222 */ s16 timer_222;
    /* 0x224 */ s16 attack_state;
    /* 0x226 */ s16 was_hit;
    /* 0x228 */ u8 pad_228[0x8];
    /* 0x230 */ f32 plane_out[4];
    /* 0x240 */ u8 pad_240[0x20];
    /* 0x260 */ f32 up[4];
    /* 0x270 */ f32 wobble_270[2];
    /* 0x278 */ s16 timer_278;
    /* 0x27A */ u8 pad_27A[0x2];
    /* 0x27C */ f32 angle;
    /* 0x280 */ u8 pad_280[0x70];
} FlyingCreatureVars;

typedef char FlyingCreatureVarsSizeCheck[(sizeof(FlyingCreatureVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_FLYING_CREATURE_H */
