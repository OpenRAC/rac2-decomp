#ifndef STRUCTS_EFFECTS_SPARK_SHOT_SPAWN_H
#define STRUCTS_EFFECTS_SPARK_SHOT_SPAWN_H

#include "common.h"

typedef struct {
    f32 velocity[4];
    s16 timer;
    s16 count;
    u8 *owner;
    s32 value;
} SpawnVars;

#endif
