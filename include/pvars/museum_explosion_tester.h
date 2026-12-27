#ifndef PVARS_MUSEUM_EXPLOSION_TESTER_H
#define PVARS_MUSEUM_EXPLOSION_TESTER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4580.
 * Its update: UpdateMuseumExplosionTester.
 */
typedef struct MuseumExplosionTesterVars {
    /* 0x00 */ struct Moby *explosion;
    /* 0x04 */ f32 scale;
    /* 0x08 */ s32 shake_camera;
    /* 0x0C */ s32 moon_rocks;
    /* 0x10 */ s32 silvers;
    /* 0x14 */ s32 molten_rocks;
    /* 0x18 */ s32 clouds;
    /* 0x1C */ s32 lines;
    /* 0x20 */ s32 red;
    /* 0x24 */ s32 green;
    /* 0x28 */ s32 blue;
    /* 0x2C */ struct Moby *menu;
    /* 0x30 */ s32 has_distortion;
    /* 0x34 */ s32 has_shell;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 cuboid_index;
} MuseumExplosionTesterVars;

typedef char MuseumExplosionTesterVarsSizeCheck[(sizeof(MuseumExplosionTesterVars) == 0x40) ? 1 : -1];

#endif /* PVARS_MUSEUM_EXPLOSION_TESTER_H */
