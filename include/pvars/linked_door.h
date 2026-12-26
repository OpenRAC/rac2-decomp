#ifndef PVARS_LINKED_DOOR_H
#define PVARS_LINKED_DOOR_H

#include "common.h"

/*
 * Class 3833.
 * Its update: linked_l03_door_update.
 */
typedef struct LinkedDoorVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ void *unk_1C;
} LinkedDoorVars;

typedef char LinkedDoorVarsSizeCheck[(sizeof(LinkedDoorVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_DOOR_H */
