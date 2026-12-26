#ifndef PVARS_YEEDIL_TROOPER_H
#define PVARS_YEEDIL_TROOPER_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct YeedilTrooperVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0x24];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x70];
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ u8 pad_FC[0x20];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ u8 pad_120[0x54];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u16 unk_178;
    /* 0x17A */ u8 pad_17A[0x76];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ u8 pad_204[0x50];
    /* 0x254 */ void *child_254;
    /* 0x258 */ void *child_258;
    /* 0x25C */ void *child_25C;
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 pad_26C[0x10];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ void *target;
    /* 0x284 */ f32 unk_284;
} YeedilTrooperVars;

#endif /* PVARS_YEEDIL_TROOPER_H */
