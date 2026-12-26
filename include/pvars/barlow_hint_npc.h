#ifndef PVARS_BARLOW_HINT_NPC_H
#define PVARS_BARLOW_HINT_NPC_H

#include "common.h"

/*
 * Class 3496.
 * Its update: barlow_hint_npc_update.
 */
typedef struct BarlowHintNpcVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 unk_070;
    /* 0x074 */ u8 pad_074[0x74];
    /* 0x0E8 */ f32 unk_0E8;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ u8 pad_124[0xC];
} BarlowHintNpcVars;

typedef char BarlowHintNpcVarsSizeCheck[(sizeof(BarlowHintNpcVars) == 0x130) ? 1 : -1];

#endif /* PVARS_BARLOW_HINT_NPC_H */
