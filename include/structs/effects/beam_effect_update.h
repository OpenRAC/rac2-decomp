#ifndef STRUCTS_EFFECTS_BEAM_EFFECT_UPDATE_H
#define STRUCTS_EFFECTS_BEAM_EFFECT_UPDATE_H

#include "common.h"

typedef struct {
    s32 i0;
    char pad4[4];
    s32 i8;
    s32 iC;
    char pad10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
} BeamEffectVec;

#endif
