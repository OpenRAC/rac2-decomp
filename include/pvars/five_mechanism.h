#ifndef PVARS_FIVE_MECHANISM_H
#define PVARS_FIVE_MECHANISM_H

#include "common.h"

/*
 * Class 3147.
 * Its update: five_state_mechanism_update.
 */
typedef struct FiveMechanismVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} FiveMechanismVars;

typedef char FiveMechanismVarsSizeCheck[(sizeof(FiveMechanismVars) == 0x10) ? 1 : -1];

#endif /* PVARS_FIVE_MECHANISM_H */
