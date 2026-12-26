#ifndef PVARS_SIBERIUS_TRIGGER_H
#define PVARS_SIBERIUS_TRIGGER_H

#include "common.h"

/*
 * Class 3943.
 * Its update: siberius_trigger_update.
 */
typedef struct SiberiusTriggerVars {
    /* 0x00 */ s32 was_triggered;
    /* 0x04 */ s32 timer;
    /* 0x08 */ u8 pad_08[0x8];
} SiberiusTriggerVars;

typedef char SiberiusTriggerVarsSizeCheck[(sizeof(SiberiusTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SIBERIUS_TRIGGER_H */
