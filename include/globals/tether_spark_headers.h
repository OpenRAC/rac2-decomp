#ifndef GLOBALS_TETHER_SPARK_HEADERS_H
#define GLOBALS_TETHER_SPARK_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_spark_headers: points per spark. */
typedef struct TetherSparkHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherSparkHeaders;

#endif
