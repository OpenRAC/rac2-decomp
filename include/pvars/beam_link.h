#ifndef PVARS_BEAM_LINK_H
#define PVARS_BEAM_LINK_H

#include "common.h"

/*
 * Class 3337.
 * Its update: UpdateBeamLink.
 */
typedef struct BeamLinkVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 end[4];
    /* 0x20 */ s32 target;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 sag;
} BeamLinkVars;

#endif /* PVARS_BEAM_LINK_H */
