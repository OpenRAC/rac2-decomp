#ifndef PVARS_THREE_SCROLL_OFFSETS_H
#define PVARS_THREE_SCROLL_OFFSETS_H

#include "common.h"

/*
 * Class 2427.
 * Its update: UpdateThreeScrollOffsets.
 */
typedef struct ThreeScrollOffsetsVars {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ s32 unk_00C;
    /* 0x010 */ u8 pad_010[0x1F0];
} ThreeScrollOffsetsVars;

typedef char ThreeScrollOffsetsVarsSizeCheck[(sizeof(ThreeScrollOffsetsVars) == 0x200) ? 1 : -1];

#endif /* PVARS_THREE_SCROLL_OFFSETS_H */
