#ifndef PVARS_ELEVATOR_H
#define PVARS_ELEVATOR_H

#include "structs/moby_blocks.h"

/*
 * Class 4675.
 * Its update: elevator_l20_update.
 */
typedef struct ElevatorVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 acceleration;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 slot_index;
} ElevatorVars;

typedef char ElevatorVarsSizeCheck[(sizeof(ElevatorVars) == 0x80) ? 1 : -1];

#endif /* PVARS_ELEVATOR_H */
