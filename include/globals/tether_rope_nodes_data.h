#ifndef GLOBALS_TETHER_ROPE_NODES_DATA_H
#define GLOBALS_TETHER_ROPE_NODES_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l11_rope_nodes: Node5 vec per rope. */
typedef struct TetherRopeNodesData {
    /* 0x000 */ VecQuad unk_000[5];
} TetherRopeNodesData;

#endif
