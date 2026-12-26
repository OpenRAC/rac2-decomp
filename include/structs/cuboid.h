#ifndef STRUCTS_CUBOID_H
#define STRUCTS_CUBOID_H
#include "common.h"

/*
 * A box of the level. It is also used as a marker: only its place and its rotation count then.
 * coll_point_inside_region tests a point with the second matrix.
 */
typedef struct Cuboid {
    /* 0x00 */ f32 axes[3][4]; /* its three sides, as long as the box */
    /* 0x30 */ f32 position[4]; /* the middle */
    /* 0x40 */ f32 inverse[3][4];
    /* 0x70 */ f32 rotation[4];
} Cuboid;

#endif
