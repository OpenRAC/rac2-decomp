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
    /* 0x00 */ s32 frames;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ struct Moby *child_08;
    /* 0x0C */ struct Moby *child_0C;
    /* 0x10 */ s32 light;
} HeroLightningBurstVars;

#endif /* PVARS_HERO_LIGHTNING_BURST_H */
