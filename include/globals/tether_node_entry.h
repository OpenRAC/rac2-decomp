#ifndef GLOBALS_TETHER_NODE_ENTRY_H
#define GLOBALS_TETHER_NODE_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l15_node_table: Node5 per tether. */
typedef struct TetherNodeEntry {
    /* 0x000 */ VecQuad unk_000[5];
} TetherNodeEntry;

#endif
