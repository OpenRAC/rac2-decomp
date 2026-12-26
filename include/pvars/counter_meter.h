#ifndef PVARS_COUNTER_METER_H
#define PVARS_COUNTER_METER_H

#include "common.h"

/*
 * Class 2547.
 * Its update: counter_meter_update.
 */
typedef struct CounterMeterVars {
    /* 0x00 */ s32 live_count;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
} CounterMeterVars;

typedef char CounterMeterVarsSizeCheck[(sizeof(CounterMeterVars) == 0x10) ? 1 : -1];

#endif /* PVARS_COUNTER_METER_H */
