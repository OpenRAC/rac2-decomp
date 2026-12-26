#ifndef PVARS_OBJECT_GROUP_H
#define PVARS_OBJECT_GROUP_H

#include "common.h"

/*
 * Class 3212.
 * Its update: object_group_toggle_update.
 */
typedef struct ObjectGroupVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ u8 pad_14[0xC];
} ObjectGroupVars;

typedef char ObjectGroupVarsSizeCheck[(sizeof(ObjectGroupVars) == 0x20) ? 1 : -1];

#endif /* PVARS_OBJECT_GROUP_H */
