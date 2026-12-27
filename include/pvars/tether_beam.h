#ifndef PVARS_TETHER_BEAM_H
#define PVARS_TETHER_BEAM_H

#include "common.h"

struct Moby;

/*
 * A beam that holds something.
 * Its function: gfx_draw_tether_beam_red.
 */
typedef struct TetherBeamVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ f32 start[4];
    /* 0x270 */ f32 end[4];
} TetherBeamVars;

#endif /* PVARS_TETHER_BEAM_H */
