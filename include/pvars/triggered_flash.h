#ifndef PVARS_TRIGGERED_FLASH_H
#define PVARS_TRIGGERED_FLASH_H

#include "common.h"

/*
 * Class 4335.
 * Its update: triggered_flash_update.
 */
typedef struct TriggeredFlashVars {
    /* 0x00 */ s32 stays_on;
    /* 0x04 */ u8 pad_04[0xC];
} TriggeredFlashVars;

typedef char TriggeredFlashVarsSizeCheck[(sizeof(TriggeredFlashVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGERED_FLASH_H */
