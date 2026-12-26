#ifndef GLOBALS_TETHER_HANG_NODES_H
#define GLOBALS_TETHER_HANG_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hang_nodes: Node5 per chain. */
typedef struct TetherHangNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherHangNodes;

#endif
