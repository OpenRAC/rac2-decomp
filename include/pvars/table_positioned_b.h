#ifndef PVARS_TABLE_POSITIONED_B_H
#define PVARS_TABLE_POSITIONED_B_H

#include "common.h"

/*
 * Class 2645 (MOBY_CLASS_TABLE_POSITIONED_B).
 * Its update: table_positioned_b_update.
 */
typedef struct TablePositionedBVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 elapsed;
    /* 0x0C */ f32 phase;
    /* 0x10 */ u8 *target;
} TablePositionedBVars;

#endif /* PVARS_TABLE_POSITIONED_B_H */
