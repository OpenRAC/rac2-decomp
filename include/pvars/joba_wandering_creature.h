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
    /* 0x110 */ f32 unk_110[4];
    /* 0x120 */ f32 target[4];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ f32 radius;
    /* 0x13C */ u8 pad_13C[0x4];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ u8 pad_148[0x8];
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 pad_154[0x8C];
} JobaWanderingCreatureVars;

typedef char JobaWanderingCreatureVarsSizeCheck[(sizeof(JobaWanderingCreatureVars) == 0x1E0) ? 1 : -1];

#endif /* PVARS_JOBA_WANDERING_CREATURE_H */
