#ifndef PVARS_TRIGGERED_MOVER_H
#define PVARS_TRIGGERED_MOVER_H

#include "common.h"

/*
 * Class 2539.
 * Its update: triggered_mover_update_l04.
 */
typedef struct TriggeredMoverVars {
    /* 0x00 */ s32 first_target;
    /* 0x04 */ s32 second_target;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ void *target;
    /* 0x10 */ f32 start_position[4];
    /* 0x20 */ f32 last_goal;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 base_z;
    /* 0x2C */ u8 pad_2C[0x8];
    /* 0x34 */ s32 sound;
    /* 0x38 */ s32 mode;
    /* 0x3C */ u8 pad_3C[0x4];
} TriggeredMoverVars;

typedef char TriggeredMoverVarsSizeCheck[(sizeof(TriggeredMoverVars) == 0x40) ? 1 : -1];

#endif /* PVARS_TRIGGERED_MOVER_H */
