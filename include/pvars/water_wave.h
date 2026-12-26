#ifndef PVARS_WATER_WAVE_H
#define PVARS_WATER_WAVE_H

#include "common.h"

/*
 * Class 4944.
 * Its update: water_wave_update.
 */
typedef struct WaterWaveVars {
    /* 0x00 */ f32 phase_a;
    /* 0x04 */ f32 phase_b;
    /* 0x08 */ f32 phase_c;
    /* 0x0C */ f32 phase_d;
    /* 0x10 */ f32 offset;
    /* 0x14 */ f32 step;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} WaterWaveVars;

typedef char WaterWaveVarsSizeCheck[(sizeof(WaterWaveVars) == 0x30) ? 1 : -1];

#endif /* PVARS_WATER_WAVE_H */
