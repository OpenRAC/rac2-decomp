#ifndef GLOBALS_TETHER_LINK_POINT_ENTRY_H
#define GLOBALS_TETHER_LINK_POINT_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_link_point_table: p array per rope. */
typedef struct TetherLinkPointEntry {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherLinkPointEntry;

#endif
