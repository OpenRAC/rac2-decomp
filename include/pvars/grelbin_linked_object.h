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
    /* 0x14 */ s32 linked_moby;
    /* 0x18 */ s32 start_moby;
    /* 0x1C */ s32 end_moby;
    /* 0x20 */ s32 group_flag;
    /* 0x24 */ s32 is_flag_changed;
    /* 0x28 */ s32 duration;
    /* 0x2C */ s32 ratio;
    /* 0x30 */ f32 start_height;
    /* 0x34 */ f32 end_height;
    /* 0x38 */ s32 cuboid_index_38;
    /* 0x3C */ u8 pad_3C[0x4];
} GrelbinLinkedObjectVars;

typedef char GrelbinLinkedObjectVarsSizeCheck[(sizeof(GrelbinLinkedObjectVars) == 0x40) ? 1 : -1];

#endif /* PVARS_GRELBIN_LINKED_OBJECT_H */
