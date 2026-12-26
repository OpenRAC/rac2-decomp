#ifndef PVARS_JOBA_FIGHTER_H
#define PVARS_JOBA_FIGHTER_H

#include "structs/moby_blocks.h"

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
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 pad_244[0x8];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x4];
    /* 0x254 */ s16 unk_254;
    /* 0x256 */ s16 unk_256;
    /* 0x258 */ u8 pad_258[0x8];
} JobaFighterVars;

typedef char JobaFighterVarsSizeCheck[(sizeof(JobaFighterVars) == 0x260) ? 1 : -1];

#endif /* PVARS_JOBA_FIGHTER_H */
