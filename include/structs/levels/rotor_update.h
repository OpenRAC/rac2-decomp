#ifndef STRUCTS_LEVELS_ROTOR_UPDATE_H
#define STRUCTS_LEVELS_ROTOR_UPDATE_H

#include "common.h"

typedef struct {
    f32 scale;
    f32 spin;
    f32 wobble[2];
    f32 roll;
    f32 fade;
    s32 slot;
} SpinState;

#endif
