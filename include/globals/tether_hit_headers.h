#ifndef GLOBALS_TETHER_HIT_HEADERS_H
#define GLOBALS_TETHER_HIT_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hit_headers: Hdr5 array. */
typedef struct TetherHitHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHitHeaders;

#endif
