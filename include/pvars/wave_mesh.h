#ifndef PVARS_WAVE_MESH_H
#define PVARS_WAVE_MESH_H

#include "common.h"

/*
 * Class 4371.
 * Its update: UpdateWaveMesh.
 */
typedef struct WaveMeshVars {
    /* 0x00 */ f32 phase_a;
    /* 0x04 */ f32 phase_b;
    /* 0x08 */ f32 phase_c;
    /* 0x0C */ f32 phase_d;
    /* 0x10 */ f32 offset;
    /* 0x14 */ f32 step;
    /* 0x18 */ s32 cuboid;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 scale_a;
    /* 0x24 */ f32 scale_b;
    /* 0x28 */ f32 scale_c;
    /* 0x2C */ f32 scale_d;
} WaveMeshVars;

typedef char WaveMeshVarsSizeCheck[(sizeof(WaveMeshVars) == 0x30) ? 1 : -1];

#endif /* PVARS_WAVE_MESH_H */
