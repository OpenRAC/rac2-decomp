#ifndef GLOBALS_TETHER_CHAIN_NODES_H
#define GLOBALS_TETHER_CHAIN_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_chain_nodes: from uses. */
typedef struct TetherChainNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherChainNodes;

#endif
