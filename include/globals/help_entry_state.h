#ifndef GLOBALS_HELP_ENTRY_STATE_H
#define GLOBALS_HELP_ENTRY_STATE_H
#include "common.h"

/* The record of g_weapon_experience: indexed by help id cleared. */
typedef struct HelpEntryState {
    /* 0x000 */ u8 pad_000[0xB4];
    /* 0x0B4 */ s32 changed;
} HelpEntryState;

#endif
