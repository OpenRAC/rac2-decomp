#ifndef GLOBALS_TETHER_SEGMENT_HEADERS_H
#define GLOBALS_TETHER_SEGMENT_HEADERS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l04_segment_headers: Hdr5 points. */
typedef struct TetherSegmentHeaders {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherSegmentHeaders;

#endif
