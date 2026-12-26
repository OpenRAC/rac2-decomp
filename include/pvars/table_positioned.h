#ifndef PVARS_TABLE_POSITIONED_H
#define PVARS_TABLE_POSITIONED_H

#include "common.h"

/*
 * Class 2596.
 * Its update: table_positioned_update.
 */
typedef struct TablePositionedVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ s32 entry_index;
    /* 0x08 */ s32 entry_data;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
} TablePositionedVars;

typedef char TablePositionedVarsSizeCheck[(sizeof(TablePositionedVars) == 0x20) ? 1 : -1];

#endif /* PVARS_TABLE_POSITIONED_H */
