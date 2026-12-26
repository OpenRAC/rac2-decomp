#ifndef GLOBALS_BEAM_OSCILLATOR_ENTRY_H
#define GLOBALS_BEAM_OSCILLATOR_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_beam_oscillator_table: BeamOscillator[4] beam weapon. */
typedef struct BeamOscillatorEntry {
    /* 0x000 */ f32 angle0[3];
    /* 0x00C */ f32 speeds[3];
    /* 0x018 */ f32 scale0[3];
    /* 0x024 */ f32 angle1[3];
    /* 0x030 */ f32 speeds_2[3];
    /* 0x03C */ f32 scale1[3];
    /* 0x048 */ f32 padding[2];
    /* 0x050 */ VecQuad output0;
    /* 0x060 */ VecQuad output1;
    /* 0x070 */ u8 pad_070[0x10];
} BeamOscillatorEntry;

#endif
