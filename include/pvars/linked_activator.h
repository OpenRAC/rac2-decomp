#ifndef PVARS_LINKED_ACTIVATOR_H
#define PVARS_LINKED_ACTIVATOR_H

#include "common.h"

/*
 * Class 4359.
 * Its update: moby_activate_linked.
 */
typedef struct LinkedActivatorVars {
    /* 0x00 */ s32 linked_index;
    /* 0x04 */ s32 cuboid;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 linked_moby;
    /* 0x14 */ s32 linked_moby_2;
    /* 0x18 */ s32 linked_moby_3;
    /* 0x1C */ s32 linked_moby_4;
} LinkedActivatorVars;

typedef char LinkedActivatorVarsSizeCheck[(sizeof(LinkedActivatorVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_ACTIVATOR_H */
