#ifndef PVARS_GORN_SHIP_H
#define PVARS_GORN_SHIP_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct GornShipVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0xDC];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 parts_left;
    /* 0x270 */ s32 unk_270;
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
    /* 0x450 */ u8 pad_450[0x8];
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
} GornShipVars;

#endif /* PVARS_GORN_SHIP_H */
