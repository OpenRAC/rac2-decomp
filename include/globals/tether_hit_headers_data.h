#ifndef GLOBALS_TETHER_HIT_HEADERS_DATA_H
#define GLOBALS_TETHER_HIT_HEADERS_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l07_hit_headers: per tether Hdr entries. */
typedef struct TetherHitHeadersData {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHitHeadersData;

#endif
