#ifndef GLOBALS_PAUSE_CINEMA_CONTROLLER_H
#define GLOBALS_PAUSE_CINEMA_CONTROLLER_H
#include "common.h"

/* The record of g_pause_cinema_controller: Cutscene struct pause state. */
typedef struct PauseCinemaController {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 selection;
    /* 0x008 */ s32 *strings;
    /* 0x00C */ s32 state[25];
    /* 0x070 */ u8 pad_070[0x1C];
    /* 0x08C */ void *init;
    /* 0x090 */ void *upd;
} PauseCinemaController;

#endif
