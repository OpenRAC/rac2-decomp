#ifndef PVARS_PROXIMITY_LOOP_H
#define PVARS_PROXIMITY_LOOP_H

#include "common.h"

/*
 * Class 4962.
 * Its update: proximity_loop_sound_update.
 */
typedef struct ProximityLoopVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 sound_id;
    /* 0x0C */ u8 pad_0C[0x4];
} ProximityLoopVars;

typedef char ProximityLoopVarsSizeCheck[(sizeof(ProximityLoopVars) == 0x10) ? 1 : -1];

#endif /* PVARS_PROXIMITY_LOOP_H */
