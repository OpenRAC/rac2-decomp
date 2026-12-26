#ifndef PVARS_SPINNING_TRIGGER_H
#define PVARS_SPINNING_TRIGGER_H

#include "common.h"

/*
 * Class 4032.
 * Its update: spinning_trigger_burst_update.
 */
typedef struct SpinningTriggerVars {
    /* 0x00 */ f32 spin_speed;
    /* 0x04 */ s32 state_id;
    /* 0x08 */ u8 pad_08[0x8];
} SpinningTriggerVars;

typedef char SpinningTriggerVarsSizeCheck[(sizeof(SpinningTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPINNING_TRIGGER_H */
