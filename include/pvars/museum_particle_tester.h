#ifndef PVARS_MUSEUM_PARTICLE_TESTER_H
#define PVARS_MUSEUM_PARTICLE_TESTER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4887.
 * Its update: UpdateMuseumParticleTester.
 */
typedef struct MuseumParticleTesterVars {
    /* 0x00 */ f32 velocity_x;
    /* 0x04 */ f32 velocity_y;
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 start_size;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 life;
    /* 0x28 */ s32 color;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 end_alpha;
    /* 0x38 */ s32 position_w;
    /* 0x3C */ struct Moby *child;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 cuboid_index;
    /* 0x4C */ u8 pad_4C[0x4];
} MuseumParticleTesterVars;

typedef char MuseumParticleTesterVarsSizeCheck[(sizeof(MuseumParticleTesterVars) == 0x50) ? 1 : -1];

#endif /* PVARS_MUSEUM_PARTICLE_TESTER_H */
