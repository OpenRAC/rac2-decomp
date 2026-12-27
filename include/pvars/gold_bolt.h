#ifndef PVARS_GOLD_BOLT_H
#define PVARS_GOLD_BOLT_H

#include "common.h"

struct Moby;

/*
 * A gold bolt.
 * Its function: SpawnGoldBolt.
 */
typedef struct GoldBoltVars {
    /* 0x00 */ u32 first_owner;
    /* 0x04 */ u32 second_owner;
    /* 0x08 */ u32 third_owner;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 start[4];
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 spin[4];
} GoldBoltVars;

#endif /* PVARS_GOLD_BOLT_H */
