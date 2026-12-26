#ifndef PVARS_JOBA_TRIBESMAN_H
#define PVARS_JOBA_TRIBESMAN_H

#include "structs/moby_blocks.h"

/*
 * Class 3317 (MOBY_CLASS_JOBA_TRIBESMAN).
 * Its update: tribesman_l11_update.
 */
typedef struct JobaTribesmanVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x7];
    /* 0x057 */ u8 unk_057;
    /* 0x058 */ u8 pad_058[0x8];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 unk_110[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ BreakableParts parts;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ f32 near_distance;
    /* 0x25C */ f32 far_distance;
    /* 0x260 */ s16 unk_260;
    /* 0x262 */ u8 pad_262[0x2];
    /* 0x264 */ u16 unk_264;
    /* 0x266 */ s16 unk_266;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ void *mount;
    /* 0x278 */ Moby *child_278;
    /* 0x27C */ f32 brake;
    /* 0x280 */ Moby *child_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ f32 angle_298;
    /* 0x29C */ Moby *child_29C;
    /* 0x2A0 */ u8 pad_2A0[0x68];
    /* 0x308 */ f32 angle_308;
    /* 0x30C */ u8 pad_30C[0x214];
    /* 0x520 */ s32 node_index;
    /* 0x524 */ s32 unk_524;
    /* 0x528 */ s32 unk_528;
    /* 0x52C */ u8 pad_52C[0xC];
    /* 0x538 */ f32 unk_538;
    /* 0x53C */ s32 unk_53C;
    /* 0x540 */ s32 unk_540;
    /* 0x544 */ s32 unk_544;
    /* 0x548 */ s32 unk_548;
    /* 0x54C */ s32 unk_54C;
    /* 0x550 */ u8 pad_550[0x4];
    /* 0x554 */ f32 unk_554;
    /* 0x558 */ s32 unk_558;
    /* 0x55C */ Moby *target;
    /* 0x560 */ s32 unk_560;
    /* 0x564 */ s32 unk_564;
    /* 0x568 */ s32 unk_568;
    /* 0x56C */ s32 unk_56C;
    /* 0x570 */ s32 unk_570;
    /* 0x574 */ s32 unk_574;
    /* 0x578 */ s32 unk_578;
    /* 0x57C */ s32 unk_57C;
    /* 0x580 */ s32 unk_580;
    /* 0x584 */ s32 unk_584;
    /* 0x588 */ s32 unk_588;
    /* 0x58C */ s32 unk_58C;
} JobaTribesmanVars;

typedef char JobaTribesmanVarsSizeCheck[(sizeof(JobaTribesmanVars) == 0x590) ? 1 : -1];

#endif /* PVARS_JOBA_TRIBESMAN_H */
