#ifndef STRUCTS_EFFECTS_LIGHTNING_ARCS_UPDATE_OWNED_H
#define STRUCTS_EFFECTS_LIGHTNING_ARCS_UPDATE_OWNED_H

#include "common.h"

typedef struct {
    char pad0[0x7C];
    char *owner;
    char pad80[0x88 - 0x80];
    int busy;
} LightningArcsOwnedPart;

typedef struct {
    char pad0[0x30];
    LightningArcsOwnedPart sub;
    char pad[0xD0 - 0x30 - sizeof(LightningArcsOwnedPart)];
} LightningArcsOwnedEntry;

#endif
