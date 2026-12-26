#ifndef PVARS_LINKED_ACTIVATOR_H
#define PVARS_LINKED_ACTIVATOR_H

#include "common.h"

/*
 * Class 4359.
 * Its update: moby_activate_linked.
 */
typedef struct LinkedActivatorVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} LinkedActivatorVars;

typedef char LinkedActivatorVarsSizeCheck[(sizeof(LinkedActivatorVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_ACTIVATOR_H */
