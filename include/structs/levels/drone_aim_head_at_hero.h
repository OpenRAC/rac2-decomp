#ifndef STRUCTS_LEVELS_DRONE_AIM_HEAD_AT_HERO_H
#define STRUCTS_LEVELS_DRONE_AIM_HEAD_AT_HERO_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    s8 b00[0x10];
    Vec3f v10;
    s32 p1c;
    Vec4f v20;
    Vec4f v30;
} Fr;

#endif
