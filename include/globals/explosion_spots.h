#ifndef GLOBALS_EXPLOSION_SPOTS_H
#define GLOBALS_EXPLOSION_SPOTS_H
#include "common.h"

/* One entry of g_explosion_spots: ExplosionSpot array. */
typedef struct ExplosionSpots {
    /* 0x000 */ f32 position[4];
    /* 0x010 */ s32 time;
    /* 0x014 */ f32 scale;
    /* 0x018 */ s32 camera_relative;
    /* 0x01C */ f32 shake;
} ExplosionSpots;

#endif
