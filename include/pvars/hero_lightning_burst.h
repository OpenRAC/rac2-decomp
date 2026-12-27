#ifndef PVARS_HERO_LIGHTNING_BURST_H
#define PVARS_HERO_LIGHTNING_BURST_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3303.
 * Its update: hero_lightning_burst_update.
 */
typedef struct HeroLightningBurstVars {
    /* 0x00 */ s32 node_count;              /* trail nodes that it still has */
    /* 0x04 */ s32 timer;                   /* of its state */
    /* 0x08 */ struct Moby *outer_glow;
    /* 0x0C */ struct Moby *inner_glow;
    /* 0x10 */ s32 light;                   /* point light slot, -1: none */
    /* 0x14 */ f32 radius;                  /* how far the sparks are now */
} HeroLightningBurstVars;

#endif /* PVARS_HERO_LIGHTNING_BURST_H */
