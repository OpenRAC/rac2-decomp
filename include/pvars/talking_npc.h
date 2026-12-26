#ifndef PVARS_TALKING_NPC_H
#define PVARS_TALKING_NPC_H

#include "common.h"

/*
 * Class 3678.
 * Its update: talking_npc_update.
 */
typedef struct TalkingNpcVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 unk_070;
    /* 0x074 */ u8 pad_074[0x74];
    /* 0x0E8 */ f32 unk_0E8;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ s16 timer_110;
    /* 0x112 */ s16 timer_112;
    /* 0x114 */ s16 timer_114;
    /* 0x116 */ u8 pad_116[0x2];
    /* 0x118 */ s32 cuboid_index;
    /* 0x11C */ u8 pad_11C[0x4];
} TalkingNpcVars;

typedef char TalkingNpcVarsSizeCheck[(sizeof(TalkingNpcVars) == 0x120) ? 1 : -1];

#endif /* PVARS_TALKING_NPC_H */
