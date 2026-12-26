#ifndef GLOBALS_TETHER_HEADER_ENTRY_H
#define GLOBALS_TETHER_HEADER_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_header_table: Hdr5 per tether. */
typedef struct TetherHeaderEntry {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHeaderEntry;

#endif
