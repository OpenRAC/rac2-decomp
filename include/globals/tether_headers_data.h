#ifndef GLOBALS_TETHER_HEADERS_DATA_H
#define GLOBALS_TETHER_HEADERS_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l02_headers: Hdr5 entries. */
typedef struct TetherHeadersData {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHeadersData;

#endif
