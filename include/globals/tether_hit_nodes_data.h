#ifndef GLOBALS_TETHER_HIT_NODES_DATA_H
#define GLOBALS_TETHER_HIT_NODES_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l20_hit_nodes: Node5 per tether k. */
typedef struct TetherHitNodesData {
    /* 0x000 */ VecQuad unk_000[5];
} TetherHitNodesData;

#endif
