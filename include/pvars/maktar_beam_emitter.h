#ifndef PVARS_MAKTAR_BEAM_EMITTER_H
#define PVARS_MAKTAR_BEAM_EMITTER_H

#include "common.h"

/*
 * Class 3202.
 * Its update: beam_emitter_update.
 */
typedef struct MaktarBeamEmitterVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 base_z;
    /* 0x0C */ f32 power;
    /* 0x10 */ f32 fall;
    /* 0x14 */ f32 angle_2;
    /* 0x18 */ s32 sound;
    /* 0x1C */ u8 pad_1C[0x4];
} MaktarBeamEmitterVars;

typedef char MaktarBeamEmitterVarsSizeCheck[(sizeof(MaktarBeamEmitterVars) == 0x20) ? 1 : -1];

#endif /* PVARS_MAKTAR_BEAM_EMITTER_H */
