#ifndef PVARS_TALKING_NPC_H
#define PVARS_TALKING_NPC_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 3678.
 * Its update: talking_npc_update.
 */
typedef struct TalkingNpcVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 head_yaw;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 unk_070;
    /* 0x074 */ u8 pad_074[0xC];
    /* 0x080 */ JointTurn head_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ s16 timer_110;
    /* 0x112 */ s16 timer_112;
    /* 0x114 */ s16 timer_114;
    /* 0x116 */ u8 pad_116[0x2];
    /* 0x118 */ s32 cuboid_index;
    /* 0x11C */ u8 pad_11C[0x4];
} TalkingNpcVars;

typedef char TalkingNpcVarsSizeCheck[(sizeof(TalkingNpcVars) == 0x120) ? 1 : -1];

#endif /* PVARS_TALKING_NPC_H */
