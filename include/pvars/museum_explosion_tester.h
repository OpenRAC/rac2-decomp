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
    /* 0x00 */ struct Moby *child_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 shake;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ struct Moby *child_2C;
    /* 0x30 */ s32 sound;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 cuboid_index;
} MuseumExplosionTesterVars;

typedef char MuseumExplosionTesterVarsSizeCheck[(sizeof(MuseumExplosionTesterVars) == 0x40) ? 1 : -1];

#endif /* PVARS_MUSEUM_EXPLOSION_TESTER_H */
