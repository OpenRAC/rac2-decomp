#ifndef GLOBALS_SOUND_STATE_PARAMS_H
#define GLOBALS_SOUND_STATE_PARAMS_H
#include "common.h"

/* One entry of g_sound_state_params. */
typedef struct SoundStateParams {
    /* 0x000 */ u8 pad_000[0x60];
    /* 0x060 */ u32 unk_060;
    /* 0x064 */ s32 unk_064;
    /* 0x068 */ u8 selector_68;
    /* 0x069 */ u8 axis_69;
    /* 0x06A */ u8 mode_6a;
    /* 0x06B */ u8 dirty_6b;
} SoundStateParams;

#endif
