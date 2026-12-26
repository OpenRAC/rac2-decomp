#ifndef PVARS_LASER_BOT_H
#define PVARS_LASER_BOT_H

#include "structs/moby_blocks.h"

/*
 * Class 4093 (MOBY_CLASS_MEGACORP_LASER_BOT).
 * Its update: laser_bot_update.
 */
typedef struct LaserBotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ u8 pad_200[0x80];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 cuboid_index;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0x8C];
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ u8 pad_32E[0x6];
    /* 0x334 */ s16 unk_334;
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ f32 unk_33C;
    /* 0x340 */ s32 voice_index;
    /* 0x344 */ u8 pad_344[0xC];
} LaserBotVars;

typedef char LaserBotVarsSizeCheck[(sizeof(LaserBotVars) == 0x350) ? 1 : -1];

#endif /* PVARS_LASER_BOT_H */
