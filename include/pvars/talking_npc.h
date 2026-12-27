#ifndef PVARS_TALKING_NPC_H
#define PVARS_TALKING_NPC_H

#include "structs/moby_blocks.h"

#include "common.h"

/* Moby.state */
enum TalkingNpcState {
    TALKING_NPC_WAITS_TO_MEET = 1,
    TALKING_NPC_FIRST_SCENE = 2,
    TALKING_NPC_WAITS = 3,
    TALKING_NPC_TALKS_AFTER_LOSS = 4,
    TALKING_NPC_LAST_SCENE = 5,
    TALKING_NPC_WAITS_AGAIN = 6,
    TALKING_NPC_TALKS_AGAIN = 7,
    TALKING_NPC_IS_GONE = 8
};

/*
 * Class 3678.
 * Its update: talking_npc_update.
 */
typedef struct TalkingNpcVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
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
