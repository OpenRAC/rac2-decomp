#ifndef PVARS_ROTATING_TRIGGER_BURST_H
#define PVARS_ROTATING_TRIGGER_BURST_H

#include "common.h"

/*
 * Class 4033.
 * Its update: rotating_trigger_burst_update.
 */
typedef struct RotatingTriggerBurstVars {
    /* 0x00 */ s32 state_id;
    /* 0x04 */ u8 pad_04[0xC];
} RotatingTriggerBurstVars;

typedef char RotatingTriggerBurstVarsSizeCheck[(sizeof(RotatingTriggerBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ROTATING_TRIGGER_BURST_H */
