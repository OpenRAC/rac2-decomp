#ifndef GLOBALS_ACTIVE_PICKUP_OBJECT_H
#define GLOBALS_ACTIVE_PICKUP_OBJECT_H
#include "common.h"

/* One entry of g_active_pickup_object: OBJ2 pointer. */
typedef struct ActivePickupObject {
    /* 0x000 */ u8 pad_000[0x28];
    /* 0x028 */ s32 unk_028;
    /* 0x02C */ u8 pad_02C[0x3C];
    /* 0x068 */ void *unk_068;
} ActivePickupObject;

#endif
