#ifndef GLOBALS_TETHER_SEGMENT_HEADERS_DATA_H
#define GLOBALS_TETHER_SEGMENT_HEADERS_DATA_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l22_segment_headers: Hdr5 per k. */
typedef struct TetherSegmentHeadersData {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherSegmentHeadersData;

#endif
