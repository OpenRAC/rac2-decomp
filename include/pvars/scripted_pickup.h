#ifndef PVARS_SCRIPTED_PICKUP_H
#define PVARS_SCRIPTED_PICKUP_H

#include "common.h"

/*
 * Class 1352.
 * Its update: scripted_pickup_update.
 */
typedef struct ScriptedPickupVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x14];
} ScriptedPickupVars;

typedef char ScriptedPickupVarsSizeCheck[(sizeof(ScriptedPickupVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SCRIPTED_PICKUP_H */
