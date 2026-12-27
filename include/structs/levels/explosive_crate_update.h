#ifndef STRUCTS_LEVELS_EXPLOSIVE_CRATE_UPDATE_H
#define STRUCTS_LEVELS_EXPLOSIVE_CRATE_UPDATE_H

#include "common.h"

typedef struct {
    char pad[0x5C]; s32 flags, effect, index; char pad68[8];
    f32 home[4], velocity[4], displacement[4];
    s32 node, unknownA4; f32 ground, damping; s32 pending, drawFlags;
    s16 delay, respawnDelay; s32 effectTimer;
} ExplosiveCrateUpdatePrivate;

#endif
