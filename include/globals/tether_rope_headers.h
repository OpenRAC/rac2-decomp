#ifndef GLOBALS_TETHER_ROPE_HEADERS_H
#define GLOBALS_TETHER_ROPE_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_rope_headers: hdr entries per segment. */
typedef struct TetherRopeHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherRopeHeaders;

#endif
