#ifndef PVARS_GROUPED_OBJECT_H
#define PVARS_GROUPED_OBJECT_H

#include "common.h"

/*
 * Class 2400.
 * Its update: grouped_object_update_by_state.
 */
typedef struct GroupedObjectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 group_index;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 splash_height;
    /* 0x2C */ u8 pad_2C[0x4];
} GroupedObjectVars;

typedef char GroupedObjectVarsSizeCheck[(sizeof(GroupedObjectVars) == 0x30) ? 1 : -1];

#endif /* PVARS_GROUPED_OBJECT_H */
