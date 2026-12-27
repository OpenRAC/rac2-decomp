#ifndef STRUCTS_HERO_APPLY_HERO_GRAVITY_AND_JUMP_MOTION_H
#define STRUCTS_HERO_APPLY_HERO_GRAVITY_AND_JUMP_MOTION_H

#include "common.h"

typedef struct {
    float initial, acceleration;
    int duration;
} HeroMotionEntry;

typedef struct {
    char pad[20];
    HeroMotionEntry *entries;
    int index, ticks;
    float value;
} HeroMotionSequence;

#endif
