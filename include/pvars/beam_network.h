#ifndef PVARS_BEAM_NETWORK_H
#define PVARS_BEAM_NETWORK_H

#include "common.h"

struct Moby;

/*
 * A shot that joins its targets with beams.
 * Its function: weapon_draw_beam_network.
 */
typedef struct BeamNetworkVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 strength;
} BeamNetworkVars;

#endif /* PVARS_BEAM_NETWORK_H */
