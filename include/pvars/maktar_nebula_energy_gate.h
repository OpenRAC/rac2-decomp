#ifndef PVARS_MAKTAR_NEBULA_ENERGY_GATE_H
#define PVARS_MAKTAR_NEBULA_ENERGY_GATE_H

#include "common.h"

/*
 * Class 3201.
 * Its update: energy_gate_update.
 */
typedef struct MaktarNebulaEnergyGateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 group_id;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 visible;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} MaktarNebulaEnergyGateVars;

typedef char MaktarNebulaEnergyGateVarsSizeCheck[(sizeof(MaktarNebulaEnergyGateVars) == 0x40) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_ENERGY_GATE_H */
