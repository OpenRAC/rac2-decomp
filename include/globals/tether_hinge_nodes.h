#ifndef GLOBALS_TETHER_HINGE_NODES_H
#define GLOBALS_TETHER_HINGE_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hinge_nodes: Node5 per k. */
typedef struct TetherHingeNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherHingeNodes;

#endif
