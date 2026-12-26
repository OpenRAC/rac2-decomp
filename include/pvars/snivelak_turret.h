#ifndef PVARS_SNIVELAK_TURRET_H
#define PVARS_SNIVELAK_TURRET_H

#include "structs/moby_blocks.h"

/*
 * Class 4334.
 * Its update: snivelak_turret_update.
 */
typedef struct SnivelakTurretVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x40];
    /* 0x060 */ s32 unk_060;
    /* 0x064 */ s32 unk_064;
    /* 0x068 */ u8 pad_068[0x8];
    /* 0x070 */ f32 unk_070[4];
    /* 0x080 */ f32 unk_080;
    /* 0x084 */ f32 speed;
    /* 0x088 */ s32 unk_088;
    /* 0x08C */ s32 timer;
    /* 0x090 */ f32 unk_090;
    /* 0x094 */ f32 unk_094;
    /* 0x098 */ f32 unk_098;
    /* 0x09C */ u8 pad_09C[0x8];
    /* 0x0A4 */ s32 handle;
    /* 0x0A8 */ u8 pad_0A8[0x58];
} SnivelakTurretVars;

typedef char SnivelakTurretVarsSizeCheck[(sizeof(SnivelakTurretVars) == 0x100) ? 1 : -1];

#endif /* PVARS_SNIVELAK_TURRET_H */
