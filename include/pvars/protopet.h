#ifndef PVARS_PROTOPET_H
#define PVARS_PROTOPET_H

#include "structs/moby_blocks.h"

/*
 * Class 2921 (MOBY_CLASS_PROTOPET).
 * Its update: protopet_update.
 */
typedef struct ProtopetVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 point[4];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 range;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x4];
    /* 0x258 */ void *unk_258;
    /* 0x25C */ void *group;
    /* 0x260 */ s32 configuration;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ s32 route_26C;
    /* 0x270 */ s32 cuboid_index;
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ s32 route_278;
    /* 0x27C */ s32 group_id;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0xC];
    /* 0x290 */ s16 unk_290;
    /* 0x292 */ u16 remaining;
    /* 0x294 */ s16 unk_294;
    /* 0x296 */ s16 mode;
    /* 0x298 */ s16 unk_298;
    /* 0x29A */ s16 unk_29A;
    /* 0x29C */ s16 reverse;
    /* 0x29E */ s16 unk_29E;
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ s16 unk_2A6;
    /* 0x2A8 */ u8 pad_2A8[0x88];
} ProtopetVars;

typedef char ProtopetVarsSizeCheck[(sizeof(ProtopetVars) == 0x330) ? 1 : -1];

#endif /* PVARS_PROTOPET_H */
