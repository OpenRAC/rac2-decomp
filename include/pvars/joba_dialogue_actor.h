#ifndef PVARS_JOBA_DIALOGUE_ACTOR_H
#define PVARS_JOBA_DIALOGUE_ACTOR_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 2940 (MOBY_CLASS_DESER_RIDER_JOBA).
 * Its update: UpdateJobaDialogueActor.
 */
typedef struct JobaDialogueActorVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 timer_11E;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ u8 pad_124[0xC];
} JobaDialogueActorVars;

typedef char JobaDialogueActorVarsSizeCheck[(sizeof(JobaDialogueActorVars) == 0x130) ? 1 : -1];

#endif /* PVARS_JOBA_DIALOGUE_ACTOR_H */
