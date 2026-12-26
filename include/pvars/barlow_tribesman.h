#ifndef PVARS_BARLOW_TRIBESMAN_H
#define PVARS_BARLOW_TRIBESMAN_H

#include "structs/moby_blocks.h"

/*
 * Class 4088 (MOBY_CLASS_TRIBESMAN).
 * Its update: tribesman_l04_update.
 */
typedef struct BarlowTribesmanVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x7];
    /* 0x057 */ u8 unk_057;
    /* 0x058 */ u8 pad_058[0x8];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 wander[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ void *unk_250;
    /* 0x254 */ void *unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ f32 near_distance;
    /* 0x26C */ f32 far_distance;
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ s16 unk_276;
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ void *linked;
    /* 0x288 */ Moby *child_288;
    /* 0x28C */ f32 brake;
    /* 0x290 */ Moby *child_290;
    /* 0x294 */ s32 timer;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ f32 margin;
    /* 0x2AC */ Moby *child_2AC;
    /* 0x2B0 */ u8 pad_2B0[0x4];
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x68];
    /* 0x328 */ f32 turn;
    /* 0x32C */ u8 pad_32C[0x214];
    /* 0x540 */ s32 collision;
    /* 0x544 */ s32 unk_544;
    /* 0x548 */ s32 unk_548;
    /* 0x54C */ u8 pad_54C[0xC];
    /* 0x558 */ f32 unk_558;
    /* 0x55C */ s32 unk_55C;
    /* 0x560 */ s32 unk_560;
    /* 0x564 */ s32 unk_564;
    /* 0x568 */ s32 unk_568;
    /* 0x56C */ void *unk_56C;
    /* 0x570 */ s32 unk_570;
    /* 0x574 */ s32 unk_574;
    /* 0x578 */ s32 unk_578;
    /* 0x57C */ u8 pad_57C[0x4];
} BarlowTribesmanVars;

typedef char BarlowTribesmanVarsSizeCheck[(sizeof(BarlowTribesmanVars) == 0x580) ? 1 : -1];

#endif /* PVARS_BARLOW_TRIBESMAN_H */
