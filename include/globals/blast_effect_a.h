#ifndef GLOBALS_BLAST_EFFECT_A_H
#define GLOBALS_BLAST_EFFECT_A_H
#include "common.h"

/* The record of g_blast_effect_a, g_blast_effect_b: template effect. */
typedef struct BlastEffectA {
    /* 0x000 */ s8 unk_000[32];
    /* 0x020 */ f32 scale[3];
} BlastEffectA;

#endif
