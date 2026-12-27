#ifndef PVARS_BLAST_EFFECT_H
#define PVARS_BLAST_EFFECT_H

#include "common.h"

struct Moby;

/*
 * Its update: blast_effect_update.
 */
typedef struct BlastEffectVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 growth; /* of its radius, each frame */
    /* 0x74 */ struct Moby *owner;
    /* 0x78 */ s32 timer; /* 0 until it starts to end */
    /* 0x7C */ f32 age; /* in frames */
} BlastEffectVars;

#endif /* PVARS_BLAST_EFFECT_H */
