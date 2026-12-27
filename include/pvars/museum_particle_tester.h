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
    /* 0x0C */ f32 spawn_timer;
    /* 0x10 */ s32 lifespan;
    /* 0x14 */ s32 red;
    /* 0x18 */ s32 green;
    /* 0x1C */ s32 blue;
    /* 0x20 */ s32 rotation_speed;
    /* 0x24 */ s32 start_alpha;
    /* 0x28 */ s32 end_alpha;
    /* 0x2C */ f32 start_scale;
    /* 0x30 */ f32 end_scale;
    /* 0x34 */ f32 gravity;
    /* 0x38 */ s32 position_w;
    /* 0x3C */ struct Moby *child;
    /* 0x40 */ s32 texture_set;
    /* 0x44 */ s32 texture_index;
    /* 0x48 */ s32 cuboid_index;
    /* 0x4C */ s16 min_spawn_time;
    /* 0x4E */ s16 max_spawn_time;
} MuseumParticleTesterVars;

typedef char MuseumParticleTesterVarsSizeCheck[(sizeof(MuseumParticleTesterVars) == 0x50) ? 1 : -1];

#endif /* PVARS_MUSEUM_PARTICLE_TESTER_H */
