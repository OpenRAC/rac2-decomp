#ifndef PVARS_SWITCH_CHILD_ACTIVATOR_H
#define PVARS_SWITCH_CHILD_ACTIVATOR_H

#include "common.h"

/*
 * Its update: switch_child_activator_update.
 */
typedef struct SwitchChildActivatorVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 remaining;
    /* 0x0C */ s32 cooldown;
    /* 0x10 */ s32 index[4];
    /* 0x20 */ u8 *child[4];
} SwitchChildActivatorVars;

#endif /* PVARS_SWITCH_CHILD_ACTIVATOR_H */
