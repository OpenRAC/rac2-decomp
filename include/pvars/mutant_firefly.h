#ifndef PVARS_MUTANT_FIREFLY_H
#define PVARS_MUTANT_FIREFLY_H

#include "structs/moby_blocks.h"

/*
 * Class 2633 (MOBY_CLASS_MUTANT_FIREFLY).
 * Its update: mutant_firefly_update.
 */
typedef struct MutantFireflyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ AimTarget aim;
    /* 0x120 */ u8 pad_120[0x68];
    /* 0x188 */ s16 unk_188;
    /* 0x18A */ u8 pad_18A[0x6];
    /* 0x190 */ void *unk_190;
    /* 0x194 */ u8 pad_194[0x1C];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ u8 pad_1B4[0xC];
    /* 0x1C0 */ f32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0xC];
    /* 0x1D0 */ f32 unk_1D0[4];
    /* 0x1E0 */ f32 unk_1E0[4];
    /* 0x1F0 */ s32 movement;
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x4];
    /* 0x200 */ u8 unk_200;
    /* 0x201 */ u8 unk_201;
    /* 0x202 */ s16 unk_202;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ s32 unk_208;
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ s32 shape_index;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s32 shape_b;
    /* 0x21C */ s32 shape_c;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 range;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ f32 radius;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ void *unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 timer_258;
    /* 0x25C */ s32 timer_25C;
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ f32 unk_26C;
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ f32 min_height;
    /* 0x280 */ u8 pad_280[0x8];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ void *unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
} MutantFireflyVars;

typedef char MutantFireflyVarsSizeCheck[(sizeof(MutantFireflyVars) == 0x2A0) ? 1 : -1];

#endif /* PVARS_MUTANT_FIREFLY_H */
