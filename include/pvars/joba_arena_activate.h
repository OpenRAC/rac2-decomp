#ifndef PVARS_JOBA_ARENA_ACTIVATE_H
#define PVARS_JOBA_ARENA_ACTIVATE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaArenaActivateVars {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x54];
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
} JobaArenaActivateVars;

#endif /* PVARS_JOBA_ARENA_ACTIVATE_H */
