#ifndef PVARS_FRAGMENT_BURST_H
#define PVARS_FRAGMENT_BURST_H

#include "common.h"

/*
 * Class 4073.
 * Its update: fragment_burst_update.
 */
typedef struct FragmentBurstVars {
    /* 0x00 */ s32 has_burst;
    /* 0x04 */ u8 pad_04[0xC];
} FragmentBurstVars;

typedef char FragmentBurstVarsSizeCheck[(sizeof(FragmentBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_FRAGMENT_BURST_H */
