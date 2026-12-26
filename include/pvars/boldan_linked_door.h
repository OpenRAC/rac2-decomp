#ifndef PVARS_BOLDAN_LINKED_DOOR_H
#define PVARS_BOLDAN_LINKED_DOOR_H

#include "common.h"

/*
 * Class 4432.
 * Its update: linked_l13_door_update.
 */
typedef struct BoldanLinkedDoorVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ s32 timer_28;
    /* 0x2C */ s32 sound_index;
} BoldanLinkedDoorVars;

typedef char BoldanLinkedDoorVarsSizeCheck[(sizeof(BoldanLinkedDoorVars) == 0x30) ? 1 : -1];

#endif /* PVARS_BOLDAN_LINKED_DOOR_H */
