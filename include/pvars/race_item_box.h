#ifndef PVARS_RACE_ITEM_BOX_H
#define PVARS_RACE_ITEM_BOX_H

#include "common.h"

/*
 * Class 2744 (MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX).
 * Its update: hoverbike_race_item_box_update.
 */
typedef struct RaceItemBoxVars {
    /* 0x00 */ s32 hidden_time; /* until it is back, after a racer took it */
    /* 0x04 */ s32 weapon; /* that it gives, -1: any */
    /* 0x08 */ s32 owner_index;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 phase[4];
    /* 0x20 */ f32 phase_step[4];
    /* 0x30 */ s32 alpha[4];
    /* 0x40 */ f32 size[4];
} RaceItemBoxVars;

typedef char RaceItemBoxVarsSizeCheck[(sizeof(RaceItemBoxVars) == 0x50) ? 1 : -1];

#endif /* PVARS_RACE_ITEM_BOX_H */
