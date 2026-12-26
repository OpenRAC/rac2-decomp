#ifndef PVARS_LAMP_H
#define PVARS_LAMP_H

#include "common.h"

/*
 * Class 4858 (MOBY_CLASS_LAMP).
 * Its update: lamp_update.
 */
typedef struct LampVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} LampVars;

typedef char LampVarsSizeCheck[(sizeof(LampVars) == 0x10) ? 1 : -1];

#endif /* PVARS_LAMP_H */
