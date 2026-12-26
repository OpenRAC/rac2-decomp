#ifndef PVARS_WAVE_MESH_H
#define PVARS_WAVE_MESH_H

#include "common.h"

/*
 * Class 4371.
 * Its update: UpdateWaveMesh.
 */
typedef struct WaveMeshVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} WaveMeshVars;

typedef char WaveMeshVarsSizeCheck[(sizeof(WaveMeshVars) == 0x30) ? 1 : -1];

#endif /* PVARS_WAVE_MESH_H */
