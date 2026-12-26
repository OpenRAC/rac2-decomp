#ifndef GLOBALS_SPARKLE_TRIANGLE_H
#define GLOBALS_SPARKLE_TRIANGLE_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_sparkle_triangle: triangle rows copied. */
typedef struct SparkleTriangle {
    /* 0x000 */ VecQuad corners[3];
} SparkleTriangle;

#endif
