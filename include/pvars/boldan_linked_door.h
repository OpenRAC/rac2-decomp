#ifndef PVARS_BOLDAN_LINKED_DOOR_H
#define PVARS_BOLDAN_LINKED_DOOR_H

#include "common.h"

/*
 * Class 4432.
 * Its update: linked_door_update_l13.
 */
typedef struct BoldanLinkedDoorVars {
    /* 0x00 */ s32 door_list;
    /* 0x04 */ s32 linked_moby;
    /* 0x08 */ s32 first_delay;
    /* 0x0C */ s32 second_delay;
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ s32 first_is_open;
    /* 0x18 */ s32 second_is_open;
    /* 0x1C */ s32 second_time;
    /* 0x20 */ s32 first_time;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ s32 timer_28;
    /* 0x2C */ s32 sound_index;
} BoldanLinkedDoorVars;

typedef char BoldanLinkedDoorVarsSizeCheck[(sizeof(BoldanLinkedDoorVars) == 0x30) ? 1 : -1];

#endif /* PVARS_BOLDAN_LINKED_DOOR_H */
