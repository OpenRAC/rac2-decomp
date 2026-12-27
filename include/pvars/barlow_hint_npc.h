#ifndef PVARS_BARLOW_HINT_NPC_H
#define PVARS_BARLOW_HINT_NPC_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 3496.
 * Its update: barlow_hint_npc_update.
 */
typedef struct BarlowHintNpcVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ s32 linked_moby;
    /* 0x124 */ u8 pad_124[0xC];
} BarlowHintNpcVars;

typedef char BarlowHintNpcVarsSizeCheck[(sizeof(BarlowHintNpcVars) == 0x130) ? 1 : -1];

#endif /* PVARS_BARLOW_HINT_NPC_H */
