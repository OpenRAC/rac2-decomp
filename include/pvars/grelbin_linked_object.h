#ifndef PVARS_GRELBIN_LINKED_OBJECT_H
#define PVARS_GRELBIN_LINKED_OBJECT_H

#include "common.h"

/*
 * Class 3125.
 * Its update: linked_object_mover_update.
 */
typedef struct GrelbinLinkedObjectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 cuboid_index_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 ratio;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 cuboid_index_38;
    /* 0x3C */ u8 pad_3C[0x4];
} GrelbinLinkedObjectVars;

typedef char GrelbinLinkedObjectVarsSizeCheck[(sizeof(GrelbinLinkedObjectVars) == 0x40) ? 1 : -1];

#endif /* PVARS_GRELBIN_LINKED_OBJECT_H */
