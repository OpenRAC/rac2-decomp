#ifndef GLOBALS_TETHER_ROPE_NODES_H
#define GLOBALS_TETHER_ROPE_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l08_rope_nodes: node entries per segment. */
typedef struct TetherRopeNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherRopeNodes;

#endif
