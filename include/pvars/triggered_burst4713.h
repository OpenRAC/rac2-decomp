#ifndef PVARS_TRIGGERED_BURST4713_H
#define PVARS_TRIGGERED_BURST4713_H

#include "common.h"

/*
 * Class 4713.
 * Its update: triggered_burst_update_2_l20.
 */
typedef struct TriggeredBurst4713Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} TriggeredBurst4713Vars;

typedef char TriggeredBurst4713VarsSizeCheck[(sizeof(TriggeredBurst4713Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGERED_BURST4713_H */
