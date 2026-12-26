#ifndef GLOBALS_TETHER_SPARK_NODES_DATA_H
#define GLOBALS_TETHER_SPARK_NODES_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l19_spark_nodes: vertices per spark. */
typedef struct TetherSparkNodesData {
    /* 0x000 */ VecQuad unk_000[5];
} TetherSparkNodesData;

#endif
