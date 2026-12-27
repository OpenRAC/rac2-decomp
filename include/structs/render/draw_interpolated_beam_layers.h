#ifndef STRUCTS_RENDER_DRAW_INTERPOLATED_BEAM_LAYERS_H
#define STRUCTS_RENDER_DRAW_INTERPOLATED_BEAM_LAYERS_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawInterpolatedBeamLayersVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x14];
    /* 0x4C */ void *unk_4C;
} DrawInterpolatedBeamLayersVars;

#endif
