#ifndef GLOBALS_HERO_POSITION_H
#define GLOBALS_HERO_POSITION_H
#include "common.h"

/* The record of g_hero_l06_position: point passed to region test. */
typedef struct HeroPosition {
    /* 0x000 */ f32 position[4];
    /* 0x010 */ f32 rotation[4];
} HeroPosition;

#endif
