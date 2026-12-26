#ifndef PVARS_MUSEUM_RANDOM_LOOK_H
#define PVARS_MUSEUM_RANDOM_LOOK_H

#include "common.h"

/*
 * Class 4942.
 * Its update: museum_random_look_update.
 */
typedef struct MuseumRandomLookVars {
    /* 0x00 */ s32 look;
    /* 0x04 */ f32 bob_phase;
    /* 0x08 */ f32 bob_offset;
    /* 0x0C */ f32 height;
} MuseumRandomLookVars;

typedef char MuseumRandomLookVarsSizeCheck[(sizeof(MuseumRandomLookVars) == 0x10) ? 1 : -1];

#endif /* PVARS_MUSEUM_RANDOM_LOOK_H */
