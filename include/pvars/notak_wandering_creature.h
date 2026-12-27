#ifndef PVARS_NOTAK_WANDERING_CREATURE_H
#define PVARS_NOTAK_WANDERING_CREATURE_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum NotakWanderingCreatureBehavior {
    NOTAK_CREATURE_IS_CALM = 0,
    NOTAK_CREATURE_IS_ALERT = 1, /* until call_delay has run out */
    NOTAK_CREATURE_FIGHTS = 2,
    NOTAK_CREATURE_WAS_HIT = 3
};

/* Moby.state */
enum NotakWanderingCreatureState {
    NOTAK_CREATURE_STANDS = 1,
    NOTAK_CREATURE_WANDERS = 2,
    NOTAK_CREATURE_GESTURES = 3,
    NOTAK_CREATURE_WALKS_ALERT = 4,
    NOTAK_CREATURE_NOTICES = 5,
    NOTAK_CREATURE_CHASES = 6,
    NOTAK_CREATURE_HITS = 7,
    NOTAK_CREATURE_IS_THROWN = 10
};

/*
 * Class 3504.
 * Its update: wandering_creature_update_l06.
 */
typedef struct NotakWanderingCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x10];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ u8 pad_230[0x30];
    /* 0x260 */ JointTurn joint0_turn;
    /* 0x2E0 */ f32 velocity_step[4];
    /* 0x2F0 */ f32 step[4];
    /* 0x300 */ u8 pad_300[0x10];
    /* 0x310 */ s16 call_delay;
    /* 0x312 */ s16 idle_frames;
    /* 0x314 */ s16 mood;
    /* 0x316 */ s16 was_hit;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 group_side;
    /* 0x320 */ f32 hit_angle;
    /* 0x324 */ f32 scale;
    /* 0x328 */ f32 angle;
    /* 0x32C */ f32 blend;
    /* 0x330 */ s32 stamp;
    /* 0x334 */ u8 pad_334[0xC];
} NotakWanderingCreatureVars;

typedef char NotakWanderingCreatureVarsSizeCheck[(sizeof(NotakWanderingCreatureVars) == 0x340) ? 1 : -1];

#endif /* PVARS_NOTAK_WANDERING_CREATURE_H */
