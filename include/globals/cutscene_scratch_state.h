#ifndef GLOBALS_CUTSCENE_SCRATCH_STATE_H
#define GLOBALS_CUTSCENE_SCRATCH_STATE_H
#include "common.h"

/* One entry of g_cutscene_scratch_state: two 0x40 blocks cleared at scene start. */
typedef struct CutsceneScratchState {
    /* 0x000 */ f32 unk_000[16];
} CutsceneScratchState;

#endif
