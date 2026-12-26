#ifndef STRUCTS_POINT_LIGHT_H
#define STRUCTS_POINT_LIGHT_H

#include "common.h"

/* A light at a place in the level. rac1-decomp's record (GPL-3.0): RAC2 has the same one. */
typedef struct PointLight {
    f32 red; /* 0x00: 1 is full */
    f32 green;
    f32 blue;
    f32 pad_0C;
    f32 position[3]; /* 0x10 */
    f32 radius; /* 0x1C: how far it shines */
} PointLight;

#endif /* STRUCTS_POINT_LIGHT_H */
