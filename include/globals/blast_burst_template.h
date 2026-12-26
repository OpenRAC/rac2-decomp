#ifndef GLOBALS_BLAST_BURST_TEMPLATE_H
#define GLOBALS_BLAST_BURST_TEMPLATE_H
#include "common.h"

/* The record of g_blast_burst_template: BurstSphere spawned as effect. */
typedef struct BlastBurstTemplate {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x020 */ f32 scale[3];
} BlastBurstTemplate;

#endif
