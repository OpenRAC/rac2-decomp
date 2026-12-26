#ifndef PVARS_IN_H
#define PVARS_IN_H

#include "common.h"

/*
 * Class 4875.
 * Its update: fade_in_update.
 */
typedef struct InVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} InVars;

typedef char InVarsSizeCheck[(sizeof(InVars) == 0x10) ? 1 : -1];

#endif /* PVARS_IN_H */
