#ifndef GLOBALS_WAVE_CHANNELS_H
#define GLOBALS_WAVE_CHANNELS_H
#include "common.h"

/* One entry of g_wave_channels_l00, g_wave_channels_l04: 8 entries. */
typedef struct WaveChannels {
    /* 0x000 */ u8 kind;
    /* 0x001 */ u8 permanent;
    /* 0x002 */ u8 output;
    /* 0x003 */ u8 multiply;
    /* 0x004 */ s16 delay;
    /* 0x006 */ s16 duration;
    /* 0x008 */ s16 frame;
    /* 0x00A */ s16 rise;
    /* 0x00C */ s16 fall;
    /* 0x00E */ u8 amplitude;
    /* 0x00F */ u8 bias;
} WaveChannels;

#endif
