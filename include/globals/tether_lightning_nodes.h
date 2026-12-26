#ifndef GLOBALS_TETHER_LIGHTNING_NODES_H
#define GLOBALS_TETHER_LIGHTNING_NODES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_lightning_nodes: Node5 v vectors. */
typedef struct TetherLightningNodes {
    /* 0x000 */ VecQuad unk_000[5];
} TetherLightningNodes;

#endif
