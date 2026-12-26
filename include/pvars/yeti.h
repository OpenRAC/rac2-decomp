#ifndef PVARS_YETI_H
#define PVARS_YETI_H

#include "structs/moby_blocks.h"

/*
 * Class 4304 (MOBY_CLASS_YETI).
 * Its update: yeti_update.
 */
typedef struct YetiVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 range[4];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ u8 pad_234[0xC];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x10];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ u8 pad_2A0[0x80];
} YetiVars;

typedef char YetiVarsSizeCheck[(sizeof(YetiVars) == 0x320) ? 1 : -1];

#endif /* PVARS_YETI_H */
