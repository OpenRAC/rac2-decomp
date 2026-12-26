#ifndef PVARS_BARLOW_CREATURE_H
#define PVARS_BARLOW_CREATURE_H

#include "structs/moby_blocks.h"

/*
 * Class 2234.
 * Its update: barlow_creature_update.
 */
typedef struct BarlowCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 home[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ u8 pad_128[0x4];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ f32 end_size[4];
    /* 0x270 */ f32 unk_270[4];
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ u8 pad_290[0x8];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 pad_2A2[0x4];
    /* 0x2A6 */ s16 unk_2A6;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ void *unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x4];
    /* 0x2B8 */ f32 anim;
    /* 0x2BC */ s32 timer_2BC;
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 light_slot;
    /* 0x2E4 */ f32 unk_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ s32 home_slot;
    /* 0x2F4 */ u8 pad_2F4[0xC];
    /* 0x300 */ s16 timer_300;
    /* 0x302 */ u8 pad_302[0x4];
    /* 0x306 */ u8 unk_306;
    /* 0x307 */ u8 unk_307;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
} BarlowCreatureVars;

typedef char BarlowCreatureVarsSizeCheck[(sizeof(BarlowCreatureVars) == 0x310) ? 1 : -1];

#endif /* PVARS_BARLOW_CREATURE_H */
