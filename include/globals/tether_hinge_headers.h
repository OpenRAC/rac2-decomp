#ifndef GLOBALS_TETHER_HINGE_HEADERS_H
#define GLOBALS_TETHER_HINGE_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hinge_headers: Hdr5 per k. */
typedef struct TetherHingeHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHingeHeaders;

#endif
