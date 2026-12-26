#ifndef GLOBALS_REF_L01003D427000_H
#define GLOBALS_REF_L01003D427000_H
#include "common.h"
#include "structs/vector.h"

/* One entry of ref_L01_003D4270_00. */
typedef struct RefL01003d427000 {
    /* 0x000 */ VecQuad unk_000;
    /* 0x010 */ u8 pad_010[0x20];
    /* 0x030 */ VecQuad centre;
    /* 0x040 */ s8 rest[64];
} RefL01003d427000;

#endif
