#ifndef PVARS_EFFECT_WITH_H
#define PVARS_EFFECT_WITH_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 5050.
 * Its update: effect_with_child_update.
 */
typedef struct EffectWithVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 end[4];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u8 pad_24[0x8];
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ f32 length;
    /* 0x40 */ u32 unk_40;
    /* 0x44 */ struct Moby *child;
    /* 0x48 */ u32 unk_48;
} EffectWithVars;

#endif /* PVARS_EFFECT_WITH_H */
