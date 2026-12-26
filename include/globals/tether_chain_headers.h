#ifndef GLOBALS_TETHER_CHAIN_HEADERS_H
#define GLOBALS_TETHER_CHAIN_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_chain_headers: from uses. */
typedef struct TetherChainHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherChainHeaders;

#endif
