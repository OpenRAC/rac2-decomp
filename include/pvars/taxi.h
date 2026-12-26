#ifndef PVARS_TAXI_H
#define PVARS_TAXI_H

#include "structs/moby_blocks.h"

/*
 * Class 816 (MOBY_CLASS_TAXI).
 * Its update: UpdateRouteMoby.
 */
typedef struct TaxiVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x40];
    /* 0x060 */ f32 speed;
    /* 0x064 */ s32 done;
    /* 0x068 */ f32 turn_speed;
    /* 0x06C */ f32 pitch_velocity;
    /* 0x070 */ f32 roll_velocity;
    /* 0x074 */ u8 pad_074[0x74];
    /* 0x0E8 */ f32 bob_speed;
    /* 0x0EC */ f32 bob_phase;
    /* 0x0F0 */ f32 wobble_phase;
    /* 0x0F4 */ f32 wobble_turn;
    /* 0x0F8 */ s32 table_entry;
    /* 0x0FC */ u8 pad_0FC[0x4];
    /* 0x100 */ s32 line_index;
    /* 0x104 */ u8 pad_104[0x4];
    /* 0x108 */ f32 base_z;
    /* 0x10C */ u8 pad_10C[0xA4];
} TaxiVars;

typedef char TaxiVarsSizeCheck[(sizeof(TaxiVars) == 0x1B0) ? 1 : -1];

#endif /* PVARS_TAXI_H */
