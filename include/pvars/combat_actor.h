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
    /* 0x2A0 */ u8 pad_2A0[0x200];
    /* 0x4A0 */ f32 target[4];
    /* 0x4B0 */ struct Moby *aim_moby;
    /* 0x4B4 */ f32 turn_direction;
    /* 0x4B8 */ u8 pad_4B8[0x4];
    /* 0x4BC */ f32 unk_4BC;
    /* 0x4C0 */ struct Moby *target_4C0;
    /* 0x4C4 */ s32 weapon;
    /* 0x4C8 */ u8 pad_4C8[0x4];
    /* 0x4CC */ f32 range;
    /* 0x4D0 */ s32 burst_shots;
    /* 0x4D4 */ s32 trail_slot;
    /* 0x4D8 */ s32 unk_4D8;
    /* 0x4DC */ u8 pad_4DC[0x4];
    /* 0x4E0 */ s32 group;
    /* 0x4E4 */ s32 aim_target;
    /* 0x4E8 */ s16 unk_4E8;
    /* 0x4EA */ s16 unk_4EA;
    /* 0x4EC */ s16 next_state;
    /* 0x4EE */ s16 sub_state;
    /* 0x4F0 */ s16 state_frames;
    /* 0x4F2 */ u8 pad_4F2[0xE];
} CombatActorVars;

typedef char CombatActorVarsSizeCheck[(sizeof(CombatActorVars) == 0x500) ? 1 : -1];

#endif /* PVARS_COMBAT_ACTOR_H */
