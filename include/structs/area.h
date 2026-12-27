#ifndef STRUCTS_AREA_H
#define STRUCTS_AREA_H

#include "common.h"

/* A part of the level that a group of enemies lives in. It is made of paths and volumes; each list holds their numbers. */
typedef struct Area {
    /* 0x00 */ f32 bounds[4]; /* a sphere around all of it, w is the radius */
    /* 0x10 */ s16 path_count;
    /* 0x12 */ s16 cuboid_count;
    /* 0x14 */ s16 sphere_count;
    /* 0x16 */ s16 cylinder_count;
    /* 0x18 */ s16 negative_cuboid_count; /* nothing reads these */
    /* 0x1A */ s16 wanted_frames; /* an enemy has asked who is inside; when this runs out nobody looks any more */
    /* 0x1C */ s32 *paths;
    /* 0x20 */ s32 *cuboids;
    /* 0x24 */ s32 *spheres;
    /* 0x28 */ s32 *cylinders;
    /* 0x2C */ s32 *negative_cuboids;
} Area;

/* The areas of a level, as they come from the disc. The offsets become pointers when the level loads. */
typedef struct AreaList {
    /* 0x00 */ s32 count;
    /* 0x04 */ char *paths;
    /* 0x08 */ char *cuboids;
    /* 0x0C */ char *spheres;
    /* 0x10 */ char *cylinders;
    /* 0x14 */ char *negative_cuboids;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ Area areas[1]; /* count of them */
} AreaList;

/* The list moved on by some areas, so that areas[0] is the one with this number. The game steps from the start of the
   list and not from its first area. */
#define AREA_LIST_AT(list, number) ((AreaList *)((Area *)(list) + (number)))

typedef char AreaSizeCheck[(sizeof(Area) == 0x30) ? 1 : -1];

#endif
