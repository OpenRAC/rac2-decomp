#ifndef PVARS_PULSING_SLIDING_BLOCK_H
#define PVARS_PULSING_SLIDING_BLOCK_H

#include "common.h"

/*
 * Class 2731, 2732 (MOBY_CLASS_TETHER_ANCHOR).
 * Its update: pulsing_sliding_block_update.
 */
typedef struct PulsingSlidingBlockVars {
    /* 0x00 */ f32 origin[4];
    /* 0x10 */ f32 position;
    /* 0x14 */ f32 velocity;
    /* 0x18 */ f32 angle;
} PulsingSlidingBlockVars;

#endif /* PVARS_PULSING_SLIDING_BLOCK_H */
