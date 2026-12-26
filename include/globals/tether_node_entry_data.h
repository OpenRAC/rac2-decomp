#ifndef GLOBALS_TETHER_NODE_ENTRY_DATA_H
#define GLOBALS_TETHER_NODE_ENTRY_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l17_node_table: v array per rope. */
typedef struct TetherNodeEntryData {
    /* 0x000 */ VecQuad unk_000[5];
} TetherNodeEntryData;

#endif
