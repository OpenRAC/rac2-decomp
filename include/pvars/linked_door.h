#ifndef PVARS_LINKED_DOOR_H
#define PVARS_LINKED_DOOR_H

#include "common.h"

/*
 * Class 3833.
 * Its update: linked_l03_door_update.
 */
typedef struct LinkedDoorVars {
    /* 0x00 */ s32 first_door;
    /* 0x04 */ s32 second_door;
    /* 0x08 */ s32 first_part;
    /* 0x0C */ s32 second_part;
    /* 0x10 */ s32 effect_kind;
    /* 0x14 */ s32 starts_open;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ void *other_door;
} LinkedDoorVars;

typedef char LinkedDoorVarsSizeCheck[(sizeof(LinkedDoorVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_DOOR_H */
