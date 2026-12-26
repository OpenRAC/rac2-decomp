#ifndef GLOBALS_TETHER_BOLT_HEADERS_H
#define GLOBALS_TETHER_BOLT_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_bolt_headers: Hdr5 points. */
typedef struct TetherBoltHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherBoltHeaders;

#endif
