#ifndef PVARS_RACE_ITEM_BOX_H
#define PVARS_RACE_ITEM_BOX_H

#include "common.h"

/*
 * Class 2744 (MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX).
 * Its update: hoverbike_race_item_box_update.
 */
typedef struct RaceItemBoxVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 owner_index;
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} RaceItemBoxVars;

typedef char RaceItemBoxVarsSizeCheck[(sizeof(RaceItemBoxVars) == 0x50) ? 1 : -1];

#endif /* PVARS_RACE_ITEM_BOX_H */
