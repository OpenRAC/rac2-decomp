#ifndef GLOBALS_TETHER_HAIR_BASES_H
#define GLOBALS_TETHER_HAIR_BASES_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hair_bases: Hdr5 p points. */
typedef struct TetherHairBases {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHairBases;

#endif
