#ifndef PVARS_BRAWLER_LEGS_H
#define PVARS_BRAWLER_LEGS_H

#include "structs/moby_blocks.h"

/*
 * Class 2628 (MOBY_CLASS_B2_BRAWLER_LEGS).
 * Its update: brawler_legs_update.
 */
typedef struct BrawlerLegsVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ u8 pad_142[0xE];
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ u8 pad_170[0x1];
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 pad_172[0x3F];
    /* 0x1B1 */ u8 unk_1B1;
    /* 0x1B2 */ u8 pad_1B2[0x3F];
    /* 0x1F1 */ u8 unk_1F1;
    /* 0x1F2 */ u8 pad_1F2[0x3E];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ s32 body_part;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x4];
    /* 0x260 */ Moby *unk_260;
    /* 0x264 */ void *hit_source;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 slot;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ u8 pad_27C[0x2];
    /* 0x27E */ s16 unk_27E;
    /* 0x280 */ s16 unk_280;
    /* 0x282 */ s16 unk_282;
    /* 0x284 */ s16 unk_284;
    /* 0x286 */ s16 unk_286;
    /* 0x288 */ u8 pad_288[0x2];
    /* 0x28A */ s16 unk_28A;
    /* 0x28C */ s16 unk_28C;
    /* 0x28E */ s16 unk_28E;
    /* 0x290 */ u8 pad_290[0x90];
} BrawlerLegsVars;

typedef char BrawlerLegsVarsSizeCheck[(sizeof(BrawlerLegsVars) == 0x320) ? 1 : -1];

#endif /* PVARS_BRAWLER_LEGS_H */
