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
    /* 0x14 */ s32 cuboid;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 visible;
    /* 0x20 */ f32 fade_20;
    /* 0x24 */ f32 fade_24;
    /* 0x28 */ f32 open_progress;
    /* 0x2C */ f32 angle;
    /* 0x30 */ f32 beam_1;
    /* 0x34 */ f32 beam_2;
    /* 0x38 */ f32 beam_3;
    /* 0x3C */ f32 beam_4;
} MaktarNebulaEnergyGateVars;

typedef char MaktarNebulaEnergyGateVarsSizeCheck[(sizeof(MaktarNebulaEnergyGateVars) == 0x40) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_ENERGY_GATE_H */
