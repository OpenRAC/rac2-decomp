#ifndef PVARS_THREE_CHILD_RISE_H
#define PVARS_THREE_CHILD_RISE_H

#include "common.h"

/*
 * Class 4025.
 * Its update: UpdateThreeChildRiseController.
 */
typedef struct ThreeChildRiseVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 start_z;
    /* 0x14 */ s32 timer;
    /* 0x18 */ u8 pad_18[0x8];
} ThreeChildRiseVars;

typedef char ThreeChildRiseVarsSizeCheck[(sizeof(ThreeChildRiseVars) == 0x20) ? 1 : -1];

#endif /* PVARS_THREE_CHILD_RISE_H */
