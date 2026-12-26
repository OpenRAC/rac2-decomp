#ifndef PVARS_JOBA_WANDERING_CREATURE_H
#define PVARS_JOBA_WANDERING_CREATURE_H

#include "structs/moby_blocks.h"

/*
 * Class 4357 (MOBY_CLASS_JOBA_BIRD).
 * Its update: wandering_l11_creature_update.
 */
typedef struct JobaWanderingCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ MoveController move;
    /* 0x110 */ f32 home[4];
    /* 0x120 */ f32 target[4];
    /* 0x130 */ s32 start_state;
    /* 0x134 */ f32 turn_angle;
    /* 0x138 */ f32 radius;
    /* 0x13C */ f32 turn_velocity;
    /* 0x140 */ s32 path;
    /* 0x144 */ s32 path_point;
    /* 0x148 */ f32 bob_phase;
    /* 0x14C */ f32 bob_offset;
    /* 0x150 */ s32 is_calm;
    /* 0x154 */ u8 pad_154[0xC];
    /* 0x160 */ JointTurn joint0_turn;
} JobaWanderingCreatureVars;

typedef char JobaWanderingCreatureVarsSizeCheck[(sizeof(JobaWanderingCreatureVars) == 0x1E0) ? 1 : -1];

#endif /* PVARS_JOBA_WANDERING_CREATURE_H */
