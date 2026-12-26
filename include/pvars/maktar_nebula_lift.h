#ifndef PVARS_MAKTAR_NEBULA_LIFT_H
#define PVARS_MAKTAR_NEBULA_LIFT_H

#include "structs/moby_blocks.h"

/*
 * Class 3215.
 * Its update: lift_l02_update.
 */
typedef struct MaktarNebulaLiftVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x70];
    /* 0x090 */ f32 unk_090[4];
    /* 0x0A0 */ f32 unk_0A0[4];
    /* 0x0B0 */ f32 unk_0B0;
    /* 0x0B4 */ f32 unk_0B4;
    /* 0x0B8 */ f32 unk_0B8;
    /* 0x0BC */ u8 pad_0BC[0x44];
} MaktarNebulaLiftVars;

typedef char MaktarNebulaLiftVarsSizeCheck[(sizeof(MaktarNebulaLiftVars) == 0x100) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_LIFT_H */
