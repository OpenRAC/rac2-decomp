#ifndef PVARS_MUTANT_SQUIRREL_H
#define PVARS_MUTANT_SQUIRREL_H

#include "structs/moby_blocks.h"

/*
 * Class 4020 (MOBY_CLASS_MUTANT_TEST_SQUIRREL).
 * Its update: mutant_squirrel_update.
 */
typedef struct MutantSquirrelVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ AimTarget aim;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 pad_134[0x8];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0xC];
    /* 0x150 */ MoveController move;
    /* 0x240 */ u8 pad_240[0x100];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s16 unk_360;
    /* 0x362 */ s16 unk_362;
    /* 0x364 */ s16 unk_364;
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ Moby *target_368;
    /* 0x36C */ f32 range;
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ Moby *target_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ u8 pad_37C[0x104];
} MutantSquirrelVars;

typedef char MutantSquirrelVarsSizeCheck[(sizeof(MutantSquirrelVars) == 0x480) ? 1 : -1];

#endif /* PVARS_MUTANT_SQUIRREL_H */
