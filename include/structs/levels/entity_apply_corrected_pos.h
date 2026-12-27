#ifndef STRUCTS_LEVELS_ENTITY_APPLY_CORRECTED_POS_H
#define STRUCTS_LEVELS_ENTITY_APPLY_CORRECTED_POS_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosEntityApplyVars {
    /* 0x00 */ u8 pad_00[0x220];
    /* 0x220 */ s32 pool_index;
    /* 0x224 */ u8 pad_224[0x158];
    /* 0x37C */ s32 unk_37C;
} AranosEntityApplyVars;

#endif
