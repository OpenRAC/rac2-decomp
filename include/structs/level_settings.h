#ifndef STRUCTS_LEVEL_SETTINGS_H
#define STRUCTS_LEVEL_SETTINGS_H

#include "common.h"

/*
 * The first part of the gameplay file of a level, as LoadLevelData reads it: the background colour (three ints) and the
 * fog colour (three ints), then these records one after another, then the number of sounds that every level has.
 * The names of the ship's values are the ones that the level editors for this game use.
 */
typedef struct LevelFogSettings {
    /* 0x00 */ f32 near_distance;
    /* 0x04 */ f32 far_distance;
    /* 0x08 */ f32 near_intensity;
    /* 0x0C */ f32 far_intensity;
    /* 0x10 */ f32 death_height; /* falling under it kills the hero */
} LevelFogSettings;

typedef struct LevelStartSettings {
    /* 0x00 */ s32 is_spherical; /* the level is a ball, as the moons */
    /* 0x04 */ f32 sphere_center[3];
    /* 0x10 */ f32 ship_position[4]; /* the last one is the turn */
} LevelStartSettings;

typedef struct LevelShipSettings {
    /* 0x00 */ s32 path;
    /* 0x04 */ s32 camera_start_cuboid;
    /* 0x08 */ s32 camera_end_cuboid;
    /* 0x0C */ s32 pad_0C;
} LevelShipSettings;

/* Where a level changes from one part (chunk) to the next. One is always there. */
typedef struct LevelChunkPlane {
    /* 0x00 */ f32 point[3];
    /* 0x0C */ s32 count; /* only in the first one: how many there are */
    /* 0x10 */ f32 normal[3];
    /* 0x1C */ s32 pad_1C;
} LevelChunkPlane;

#endif /* STRUCTS_LEVEL_SETTINGS_H */
