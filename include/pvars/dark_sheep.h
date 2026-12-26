#ifndef PVARS_DARK_SHEEP_H
#define PVARS_DARK_SHEEP_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3760 (MOBY_CLASS_DARK_SHEEP).
 * Its update: dark_sheep_update.
 */
typedef struct DarkSheepVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 turn_velocity;
    /* 0x5C */ u8 pad_5C[0x14];
    /* 0x70 */ s32 idle_delay;
    /* 0x74 */ u8 pad_74[0x4];
    /* 0x78 */ s32 frames;
    /* 0x7C */ struct Moby *target;
} DarkSheepVars;

#endif /* PVARS_DARK_SHEEP_H */
