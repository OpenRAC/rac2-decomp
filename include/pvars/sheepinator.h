#ifndef PVARS_SHEEPINATOR_H
#define PVARS_SHEEPINATOR_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SheepinatorVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *owner;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} SheepinatorVars;

#endif /* PVARS_SHEEPINATOR_H */
