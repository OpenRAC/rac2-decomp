#ifndef STRUCTS_AMMO_DEF_H
#define STRUCTS_AMMO_DEF_H

#include "common.h"

/* The part of an item's definition that an ammo pickup needs. */

typedef struct {
    u8 pad00[0x38]; s16 sound_multiple, sound_single;
    u8 pad3C[0x8E - 0x3C]; u16 max_ammo; u8 pad90[0x50];
} AmmoDef;

#endif
