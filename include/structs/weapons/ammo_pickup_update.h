#ifndef STRUCTS_WEAPONS_AMMO_PICKUP_UPDATE_H
#define STRUCTS_WEAPONS_AMMO_PICKUP_UPDATE_H

#include "common.h"

typedef struct {
    char pad_00[0x38]; s16 multiple_sound; s16 single_sound;
    char pad_3C[2]; s16 moby_class;
    char pad_40[0x4E]; u16 capacity;
    char pad_90[0x50];
} PickupResource;

#endif
