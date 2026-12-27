#ifndef PVARS_LINKED_DOOR_H
#define PVARS_LINKED_DOOR_H

#include "common.h"

struct Moby;

/* Moby.state */
enum LinkedDoorState {
    LINKED_DOOR_IS_LOCKED = 1, /* until its two parts are gone */
    LINKED_DOOR_IS_UNLOCKED = 2,
    LINKED_DOOR_WAITS_FOR_OTHER = 3,
    LINKED_DOOR_IS_OPEN = 4
};

/*
 * Class 3833.
 * Its update: linked_door_update_l03.
 */
typedef struct LinkedDoorVars {
    /* 0x00 */ s32 first_door;
    /* 0x04 */ s32 second_door;
    /* 0x08 */ s32 first_part;
    /* 0x0C */ s32 second_part;
    /* 0x10 */ s32 effect_kind;
    /* 0x14 */ s32 starts_open;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ struct Moby *other_door;
} LinkedDoorVars;

typedef char LinkedDoorVarsSizeCheck[(sizeof(LinkedDoorVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_DOOR_H */
