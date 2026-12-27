#ifndef STRUCTS_LEVELS_DRAW_WAVY_BEAM_TO_TARGET_H
#define STRUCTS_LEVELS_DRAW_WAVY_BEAM_TO_TARGET_H

#include "common.h"

/* The resident tuning shared with part_throw_front_sparks (see flamethrower_robot_update_common.c): the spark spread and
   fall speed, the two spark sizes, the two spark colours and the two byte ranges of the spark
   kind; then the beam's two widths, its two layer bytes and its two colours. */
typedef struct {
    float f[4];
} SparkRange;

typedef struct {
    float f[2];
} SparkSizes;

typedef struct {
    int i[2];
} SparkColours;

typedef struct {
    u8 b[4];
} SparkKinds;

typedef struct {
    float f[2];
} BeamWidths;

typedef struct {
    u8 b[2];
} BeamLayers;

typedef struct {
    u32 rgba[2];
} BeamColours;

#endif
