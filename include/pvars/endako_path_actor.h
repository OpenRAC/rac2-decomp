#ifndef PVARS_ENDAKO_PATH_ACTOR_H
#define PVARS_ENDAKO_PATH_ACTOR_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum EndakoPathActorBehavior {
    ENDAKO_ACTOR_IS_CALM = 0,
    ENDAKO_ACTOR_IS_ALERT = 1,
    ENDAKO_ACTOR_FIGHTS = 2,
    ENDAKO_ACTOR_WAS_HIT = 3
};

/* Moby.state */
enum EndakoPathActorState {
    ENDAKO_ACTOR_STANDS = 1,
    ENDAKO_ACTOR_LOOKS_AROUND = 2,
    ENDAKO_ACTOR_STARTS_WALK = 3,
    ENDAKO_ACTOR_WALKS = 4,
    ENDAKO_ACTOR_AIMS = 5,
    ENDAKO_ACTOR_SHOOTS = 6
};

/*
 * Class 4092 (MOBY_CLASS_MEGACORP_RIVET_BOT).
 * Its update: UpdateEndakoPathActor.
 */
typedef struct EndakoPathActorVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 path;
    /* 0x214 */ s32 aim_target;
    /* 0x218 */ f32 distance;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ JointTurn joint0_turn;
    /* 0x2A0 */ JointTurn joint1_turn;
    /* 0x320 */ u8 pad_320[0x10];
    /* 0x330 */ s16 look_delay;
    /* 0x332 */ s16 timer;
    /* 0x334 */ u8 pad_334[0x2];
    /* 0x336 */ s16 was_hit;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ f32 throw_distance;
    /* 0x340 */ f32 path_distance;
    /* 0x344 */ u8 pad_344[0x4];
    /* 0x348 */ f32 throw_speed;
    /* 0x34C */ s32 attack_delay;
    /* 0x350 */ s32 slot;
    /* 0x354 */ s16 unk_354;
    /* 0x356 */ s16 unk_356;
    /* 0x358 */ u8 pad_358[0x8];
    /* 0x360 */ JointTurn joint5_turn;
} EndakoPathActorVars;

typedef char EndakoPathActorVarsSizeCheck[(sizeof(EndakoPathActorVars) == 0x3E0) ? 1 : -1];

#endif /* PVARS_ENDAKO_PATH_ACTOR_H */
