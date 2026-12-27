#ifndef STRUCTS_LAVA_GUN_EFFECTS_H
#define STRUCTS_LAVA_GUN_EFFECTS_H

#include "common.h"

/* Slots of the effect pools that the Lava Gun looks through for a free one. */

typedef struct {
    char pad[0x30];
    int active;
    char rest[12];
} EffectParticleSlot;

typedef struct {
    char pad[0x514];
    int active;
    char rest[24];
} EffectLargeSlot;

typedef struct {
    char pad[0x38];
    int handle;
    int rest;
} EffectHandleSlot;

#endif
