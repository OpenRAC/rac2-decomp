#ifndef PVARS_FLASH_H
#define PVARS_FLASH_H

#include "common.h"

/*
 * Class 4419.
 * Its update: hit_l00_flash_update.
 */
typedef struct FlashVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} FlashVars;

typedef char FlashVarsSizeCheck[(sizeof(FlashVars) == 0x10) ? 1 : -1];

#endif /* PVARS_FLASH_H */
