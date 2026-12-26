#ifndef GLOBALS_TETHER_SPARK_POINTS_H
#define GLOBALS_TETHER_SPARK_POINTS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_spark_points: Hdr5 entries. */
typedef struct TetherSparkPoints {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherSparkPoints;

#endif
