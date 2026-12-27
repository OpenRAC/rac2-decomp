#ifndef STRUCTS_MUSEUM_SHARD_H
#define STRUCTS_MUSEUM_SHARD_H

#include "common.h"

/* A shard of broken glass: how long it lives, and whether it is stuck. */

typedef struct {
    char pad00[0x14];
    float life;
    float fade;
    char pad1C[0x26 - 0x1C];
    s16 timer;
    char pad28[0x34 - 0x28];
    s32 stuck;
} ShardVars;

#endif
