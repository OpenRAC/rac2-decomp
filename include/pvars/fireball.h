#ifndef PVARS_FIREBALL_H
#define PVARS_FIREBALL_H

#include "common.h"

struct Moby;

/*
 * Class 3998.
 * Its update: fireball_update.
 */
typedef struct FireballVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ struct Moby *owner;
    /* 0x28 */ s16 life;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 damage;
} FireballVars;

#endif /* PVARS_FIREBALL_H */
