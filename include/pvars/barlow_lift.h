#ifndef PVARS_BARLOW_LIFT_H
#define PVARS_BARLOW_LIFT_H

#include "common.h"

/*
 * Class 3302.
 * Its update: barlow_lift_update.
 */
typedef struct BarlowLiftVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
} BarlowLiftVars;

typedef char BarlowLiftVarsSizeCheck[(sizeof(BarlowLiftVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BARLOW_LIFT_H */
