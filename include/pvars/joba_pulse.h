#ifndef PVARS_JOBA_PULSE_H
#define PVARS_JOBA_PULSE_H

#include "common.h"

/*
 * Class 3657.
 * Its update: UpdateJobaPulseController.
 */
typedef struct JobaPulseVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} JobaPulseVars;

typedef char JobaPulseVarsSizeCheck[(sizeof(JobaPulseVars) == 0x10) ? 1 : -1];

#endif /* PVARS_JOBA_PULSE_H */
