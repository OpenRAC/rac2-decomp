#ifndef PVARS_GORN_SHIP_H
#define PVARS_GORN_SHIP_H

#include "structs/moby_blocks.h"

/*
 * Class 4625.
 * Its update: gorn_ship_update.
 */
typedef struct GornShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 parts_left;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ s32 timer_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ f32 unk_27C;
    /* 0x280 */ u8 pad_280[0x180];
    /* 0x400 */ f32 angles[4];
    /* 0x410 */ f32 unk_410[4];
    /* 0x420 */ u8 pad_420[0x10];
    /* 0x430 */ f32 unk_430[4];
    /* 0x440 */ s32 unk_440;
    /* 0x444 */ s32 timer_444;
    /* 0x448 */ s32 unk_448;
    /* 0x44C */ s32 route_index;
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 shot_index;
    /* 0x458 */ s32 sound;
    /* 0x45C */ s32 unk_45C;
    /* 0x460 */ u8 pad_460[0x83];
    /* 0x4E3 */ u8 unk_4E3;
    /* 0x4E4 */ u8 pad_4E4[0xC];
    /* 0x4F0 */ f32 unk_4F0[4];
    /* 0x500 */ u8 pad_500[0x23];
    /* 0x523 */ u8 unk_523;
    /* 0x524 */ u8 pad_524[0xC];
    /* 0x530 */ f32 unk_530[4];
    /* 0x540 */ u8 pad_540[0x23];
    /* 0x563 */ u8 unk_563;
    /* 0x564 */ u8 pad_564[0xC];
    /* 0x570 */ f32 unk_570[4];
    /* 0x580 */ u8 pad_580[0x23];
    /* 0x5A3 */ u8 unk_5A3;
    /* 0x5A4 */ u8 pad_5A4[0xC];
    /* 0x5B0 */ f32 unk_5B0[4];
    /* 0x5C0 */ u8 pad_5C0[0x23];
    /* 0x5E3 */ u8 unk_5E3;
    /* 0x5E4 */ u8 pad_5E4[0xC];
    /* 0x5F0 */ f32 unk_5F0[4];
    /* 0x600 */ u8 pad_600[0x23];
    /* 0x623 */ u8 unk_623;
    /* 0x624 */ u8 pad_624[0xC];
    /* 0x630 */ f32 unk_630[4];
    /* 0x640 */ u8 pad_640[0x20];
} GornShipVars;

typedef char GornShipVarsSizeCheck[(sizeof(GornShipVars) == 0x660) ? 1 : -1];

#endif /* PVARS_GORN_SHIP_H */
