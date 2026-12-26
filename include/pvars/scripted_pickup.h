#ifndef PVARS_SCRIPTED_PICKUP_H
#define PVARS_SCRIPTED_PICKUP_H

#include "common.h"

/*
 * Class 1352.
 * Its update: scripted_pickup_update.
 */
typedef struct ScriptedPickupVars {
    /* 0x00 */ s32 group;
    /* 0x04 */ s32 frames;
    /* 0x08 */ f32 step;
    /* 0x0C */ s32 target;
    /* 0x10 */ s32 parameter;
    /* 0x14 */ u8 expected_state;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 exit_vehicle;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 pad_18[0x8];
} ScriptedPickupVars;

typedef char ScriptedPickupVarsSizeCheck[(sizeof(ScriptedPickupVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SCRIPTED_PICKUP_H */
