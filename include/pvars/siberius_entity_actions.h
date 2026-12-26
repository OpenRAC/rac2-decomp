#ifndef PVARS_SIBERIUS_ENTITY_ACTIONS_H
#define PVARS_SIBERIUS_ENTITY_ACTIONS_H

#include "structs/moby_blocks.h"

/*
 * Class 3369.
 * Its update: UpdateSiberiusEntityActions.
 */
typedef struct SiberiusEntityActionsVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ u8 pad_230[0x80];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x10];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x4];
    /* 0x2DC */ f32 smoothed_angle;
    /* 0x2E0 */ u8 pad_2E0[0x10];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ f32 target[4];
    /* 0x310 */ f32 unk_310[4];
    /* 0x320 */ f32 unk_320[4];
    /* 0x330 */ void *unk_330;
    /* 0x334 */ void *unk_334;
    /* 0x338 */ void *platform;
    /* 0x33C */ f32 unk_33C;
    /* 0x340 */ u8 pad_340[0x4];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ u8 pad_348[0x8];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 pad_354[0x1C];
} SiberiusEntityActionsVars;

typedef char SiberiusEntityActionsVarsSizeCheck[(sizeof(SiberiusEntityActionsVars) == 0x370) ? 1 : -1];

#endif /* PVARS_SIBERIUS_ENTITY_ACTIONS_H */
