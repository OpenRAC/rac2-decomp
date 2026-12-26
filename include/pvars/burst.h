#ifndef PVARS_BURST_H
#define PVARS_BURST_H

#include "common.h"

/*
 * Class 4767.
 * Its update: burst_update.
 */
typedef struct BurstVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} BurstVars;

typedef char BurstVarsSizeCheck[(sizeof(BurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BURST_H */
