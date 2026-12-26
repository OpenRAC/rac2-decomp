#ifndef PVARS_BEAM_HAZARD_H
#define PVARS_BEAM_HAZARD_H

#include "common.h"

/*
 * Class 2953.
 * Its update: beam_hazard_update.
 */
typedef struct BeamHazardVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ u8 pad_0A[0x6];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ u8 pad_15[0x1B];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 timer_32;
    /* 0x34 */ s16 timer_34;
    /* 0x36 */ s16 sound;
    /* 0x38 */ u8 pad_38[0x8];
} BeamHazardVars;

typedef char BeamHazardVarsSizeCheck[(sizeof(BeamHazardVars) == 0x40) ? 1 : -1];

#endif /* PVARS_BEAM_HAZARD_H */
