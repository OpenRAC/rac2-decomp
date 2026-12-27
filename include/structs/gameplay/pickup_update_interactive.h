#ifndef STRUCTS_GAMEPLAY_PICKUP_UPDATE_INTERACTIVE_H
#define STRUCTS_GAMEPLAY_PICKUP_UPDATE_INTERACTIVE_H

#include "common.h"

typedef struct PickupVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s16 unk_0C;
} PickupVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PickupUpdateInteractiveVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s16 unk_0C;
} PickupUpdateInteractiveVars;

#endif
