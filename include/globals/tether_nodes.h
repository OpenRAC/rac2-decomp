#ifndef GLOBALS_TETHER_NODES_H
#define GLOBALS_TETHER_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l01_nodes: Node5 array. */
typedef struct TetherNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherNodes;

#endif
