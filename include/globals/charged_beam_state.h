#ifndef GLOBALS_CHARGED_BEAM_STATE_H
#define GLOBALS_CHARGED_BEAM_STATE_H
#include "common.h"

/* The record of g_charged_beam_state: time mode struct. */
typedef struct ChargedBeamState {
    /* 0x000 */ s32 mode;
    /* 0x004 */ u8 pad_004[0x18];
    /* 0x01C */ f32 time;
} ChargedBeamState;

#endif
