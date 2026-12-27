#ifndef PVARS_JOBA_FIGHTER_H
#define PVARS_JOBA_FIGHTER_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum JobaFighterBehavior {
    JOBA_FIGHTER_WAITS = 2,
    JOBA_FIGHTER_FIGHTS = 3,
    JOBA_FIGHTER_WAS_HIT = 4
};

/* Moby.state */
enum JobaFighterState {
    JOBA_FIGHTER_IS_OFF = 1,
    JOBA_FIGHTER_ENTERS = 3,
    JOBA_FIGHTER_WALKS_ABOUT = 4,
    JOBA_FIGHTER_GESTURES = 5,
    JOBA_FIGHTER_COMES_CLOSER = 6,
    JOBA_FIGHTER_RUNS = 7,
    JOBA_FIGHTER_STOPS_CHARGE = 8,
    JOBA_FIGHTER_CHARGES = 9,
    JOBA_FIGHTER_HAS_RAMMED = 10,
    JOBA_FIGHTER_PUNCHES = 11,
    JOBA_FIGHTER_IS_HIT = 13
};

/*
 * Class 3577.
 * Its update: UpdateJobaCombatActor.
 */
typedef struct JobaFighterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ f32 goal[4];
    /* 0x240 */ struct Moby *target;
    /* 0x244 */ s32 group;
    /* 0x248 */ f32 turn_rate;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ Moby *aim_target;
    /* 0x254 */ s16 unk_254;
    /* 0x256 */ s16 has_attack_turn; /* the arena lets it attack now */
    /* 0x258 */ s16 idle_delay;
    /* 0x25A */ u8 pad_25A[0x6];
} JobaFighterVars;

typedef char JobaFighterVarsSizeCheck[(sizeof(JobaFighterVars) == 0x260) ? 1 : -1];

#endif /* PVARS_JOBA_FIGHTER_H */
