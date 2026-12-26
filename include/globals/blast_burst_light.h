#ifndef GLOBALS_BLAST_BURST_LIGHT_H
#define GLOBALS_BLAST_BURST_LIGHT_H
#include "common.h"

/* The record of g_blast_burst_light: BurstLight xyz 40. */
typedef struct BlastBurstLight {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x020 */ f32 color_r;
    /* 0x024 */ f32 color_g;
    /* 0x028 */ f32 color_b;
} BlastBurstLight;

#endif
