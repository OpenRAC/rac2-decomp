#ifndef PVARS_SPINNING_PARTS_GROUP_H
#define PVARS_SPINNING_PARTS_GROUP_H

#include "common.h"

/*
 * Class 3740.
 * Its update: spinning_parts_group_update.
 */
typedef struct SpinningPartsGroupVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} SpinningPartsGroupVars;

typedef char SpinningPartsGroupVarsSizeCheck[(sizeof(SpinningPartsGroupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPINNING_PARTS_GROUP_H */
