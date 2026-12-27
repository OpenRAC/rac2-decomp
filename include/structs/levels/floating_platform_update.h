#ifndef STRUCTS_LEVELS_FLOATING_PLATFORM_UPDATE_H
#define STRUCTS_LEVELS_FLOATING_PLATFORM_UPDATE_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FloatingPlatformUpdateVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 rotation_b[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 timer;
    /* 0xC8 */ void *attached;
} FloatingPlatformUpdateVars;

#endif
