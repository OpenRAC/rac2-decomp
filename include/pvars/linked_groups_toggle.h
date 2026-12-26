#ifndef PVARS_LINKED_GROUPS_TOGGLE_H
#define PVARS_LINKED_GROUPS_TOGGLE_H

#include "common.h"

/*
 * Class 3471.
 * Its update: linked_groups_toggle.
 */
typedef struct LinkedGroupsToggleVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ u8 pad_14[0xC];
} LinkedGroupsToggleVars;

typedef char LinkedGroupsToggleVarsSizeCheck[(sizeof(LinkedGroupsToggleVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_GROUPS_TOGGLE_H */
