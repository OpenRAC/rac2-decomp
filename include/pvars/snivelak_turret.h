#ifndef PVARS_SNIVELAK_TURRET_H
#define PVARS_SNIVELAK_TURRET_H

#include "structs/moby_blocks.h"

/*
 * Class 4334.
 * Its update: snivelak_turret_update.
 */
typedef struct SnivelakTurretVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ MobyRide ride;
    /* 0x060 */ s32 target_index;
    /* 0x064 */ s32 second_index;
    /* 0x068 */ u8 pad_068[0x8];
    /* 0x070 */ f32 home[4];
    /* 0x080 */ f32 turn_speed;
    /* 0x084 */ f32 speed;
    /* 0x088 */ s32 gun_side;
    /* 0x08C */ s32 timer;
    /* 0x090 */ f32 turn_offset;
    /* 0x094 */ f32 strength;
    /* 0x098 */ f32 height_speed;
    /* 0x09C */ f32 turn_velocity;
    /* 0x0A0 */ u8 pad_0A0[0x4];
    /* 0x0A4 */ s32 handle;
    /* 0x0A8 */ u8 pad_0A8[0x58];
} SnivelakTurretVars;

typedef char SnivelakTurretVarsSizeCheck[(sizeof(SnivelakTurretVars) == 0x100) ? 1 : -1];

#endif /* PVARS_SNIVELAK_TURRET_H */
