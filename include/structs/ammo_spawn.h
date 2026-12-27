#ifndef STRUCTS_AMMO_SPAWN_H
#define STRUCTS_AMMO_SPAWN_H

#include "common.h"

/* What a crate hands to the ammo that it drops. */

/* The spawned pickup's data (PickupData in update_weapon_ammo_pickup.c). */
typedef struct {
    char pad00[0x60];
    int amount;
    char pad64[4];
    int weapon;
    float f6C;
    int f70;
    char pad74[4];
    float groundZ;
} AmmoSpawnData;

#endif
