#ifndef PVARS_HOVER_TANK_H
#define PVARS_HOVER_TANK_H

#include "structs/moby_blocks.h"

/*
 * Class 3260 (MOBY_CLASS_MEGACORP_HOVER_TANK).
 * Its update: hover_tank_update.
 */
typedef struct HoverTankVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ BreakableParts parts;
    /* 0x174 */ u8 pad_174[0xC];
    /* 0x180 */ HitReaction reaction;
    /* 0x230 */ u8 pad_230[0x68];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x78];
    /* 0x314 */ f32 angle;
    /* 0x318 */ u8 pad_318[0x18];
    /* 0x330 */ f32 unk_330[4];
    /* 0x340 */ f32 unk_340;
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ u8 pad_348[0x8];
    /* 0x350 */ s32 path_index;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 pad_358[0x11];
    /* 0x369 */ u8 unk_369;
    /* 0x36A */ u16 unk_36A;
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ u8 pad_370[0x8];
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ s32 unk_37C;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ f32 distance;
    /* 0x388 */ u8 pad_388[0xA8];
} HoverTankVars;

typedef char HoverTankVarsSizeCheck[(sizeof(HoverTankVars) == 0x430) ? 1 : -1];

#endif /* PVARS_HOVER_TANK_H */
