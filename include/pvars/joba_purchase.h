#ifndef PVARS_JOBA_PURCHASE_H
#define PVARS_JOBA_PURCHASE_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 3733 (MOBY_CLASS_SHADY_SALESMAN).
 * Its update: UpdateJobaPurchaseController.
 */
typedef struct JobaPurchaseVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ s16 timer_11E;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 linked_moby;
    /* 0x128 */ u8 pad_128[0x8];
} JobaPurchaseVars;

typedef char JobaPurchaseVarsSizeCheck[(sizeof(JobaPurchaseVars) == 0x130) ? 1 : -1];

#endif /* PVARS_JOBA_PURCHASE_H */
