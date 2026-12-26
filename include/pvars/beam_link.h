#ifndef PVARS_BEAM_LINK_H
#define PVARS_BEAM_LINK_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 3337.
 * Its update: UpdateBeamLink.
 */
typedef struct BeamLinkVars {
    /* 0x00 */ f32 direction[4];
    /* 0x10 */ f32 end[4];
    /* 0x20 */ s32 target;
    /* 0x24 */ Moby *partner;
    /* 0x28 */ f32 sag;
} BeamLinkVars;

#endif /* PVARS_BEAM_LINK_H */
