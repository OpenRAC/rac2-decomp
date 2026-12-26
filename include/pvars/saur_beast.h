#ifndef PVARS_SAUR_BEAST_H
#define PVARS_SAUR_BEAST_H

#include "structs/moby_blocks.h"

/*
 * Class 3335 (MOBY_CLASS_JOBIAN_SAUR_BEAST).
 * Its update: saur_beast_update.
 */
typedef struct SaurBeastVars {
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
    /* 0x230 */ f32 end_size[4];
    /* 0x240 */ f32 unk_240[4];
    /* 0x250 */ f32 unk_250[4];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ f32 pos_override;
    /* 0x26C */ f32 near_distance;
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ s16 unk_276;
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ void *unk_27C;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ s32 timer;
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 light_slot;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x84];
} SaurBeastVars;

typedef char SaurBeastVarsSizeCheck[(sizeof(SaurBeastVars) == 0x350) ? 1 : -1];

#endif /* PVARS_SAUR_BEAST_H */
