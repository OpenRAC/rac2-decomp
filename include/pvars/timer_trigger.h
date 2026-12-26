#ifndef PVARS_TIMER_TRIGGER_H
#define PVARS_TIMER_TRIGGER_H

#include "common.h"

/*
 * Class 4922.
 * Its update: timer_trigger_update.
 */
typedef struct TimerTriggerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} TimerTriggerVars;

typedef char TimerTriggerVarsSizeCheck[(sizeof(TimerTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TIMER_TRIGGER_H */
