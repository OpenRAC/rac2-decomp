#ifndef GLOBALS_TETHER_HANG_HEADERS_H
#define GLOBALS_TETHER_HANG_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hang_headers: Hdr5 per chain. */
typedef struct TetherHangHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHangHeaders;

#endif
