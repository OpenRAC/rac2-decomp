#ifndef GLOBALS_TETHER_HIT_NODES_H
#define GLOBALS_TETHER_HIT_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hit_nodes: Node5 array. */
typedef struct TetherHitNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherHitNodes;

#endif
