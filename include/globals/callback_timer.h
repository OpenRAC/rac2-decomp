#ifndef GLOBALS_CALLBACK_TIMER_H
#define GLOBALS_CALLBACK_TIMER_H
#include "common.h"

/* The record of g_callback_timer: NativeCallbackTimer. */
typedef struct CallbackTimer {
    /* 0x000 */ u32 unk_000;
    /* 0x004 */ u32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 field0_c;
} CallbackTimer;

#endif
