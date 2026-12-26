#ifndef PVARS_WALKER_BOSS_H
#define PVARS_WALKER_BOSS_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct WalkerBossVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x8];
    /* 0x37 */ u8 unk_37;
    /* 0x38 */ u8 pad_38[0x44];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x70];
    /* 0xF0 */ f32 unk_F0[4];
    /* 0x100 */ u8 pad_100[0x40];
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ u8 pad_142[0x1E];
    /* 0x160 */ void *body_part_160;
    /* 0x164 */ u8 pad_164[0xCC];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ void *body_part_240;
    /* 0x244 */ u8 pad_244[0x8];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x8];
    /* 0x264 */ void *hit_source;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 pad_26C[0x14];
    /* 0x280 */ s16 unk_280;
    /* 0x282 */ s16 unk_282;
    /* 0x284 */ s16 unk_284;
    /* 0x286 */ s16 unk_286;
    /* 0x288 */ u8 pad_288[0x2];
    /* 0x28A */ s16 unk_28A;
    /* 0x28C */ s16 unk_28C;
    /* 0x28E */ s16 unk_28E;
} WalkerBossVars;

#endif /* PVARS_WALKER_BOSS_H */
