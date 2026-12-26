#ifndef PVARS_MUSEUM_RANDOM_LOOK_H
#define PVARS_MUSEUM_RANDOM_LOOK_H

#include "common.h"

/*
 * Class 4942.
 * Its update: museum_random_look_update.
 */
typedef struct MuseumRandomLookVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x8];
    /* 0x0C */ f32 height;
} MuseumRandomLookVars;

typedef char MuseumRandomLookVarsSizeCheck[(sizeof(MuseumRandomLookVars) == 0x10) ? 1 : -1];

#endif /* PVARS_MUSEUM_RANDOM_LOOK_H */
