#ifndef PVARS_SPAWNER1885_H
#define PVARS_SPAWNER1885_H

#include "structs/moby_blocks.h"

#include "common.h"

struct Moby;

/*
 * Class 1885.
 * Its update: SpawnerMobyUpdate.
 */
typedef struct Spawner1885Vars {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ struct Moby *unk_010;
    /* 0x014 */ u8 pad_014[0x8];
    /* 0x01C */ u8 unk_01C;
    /* 0x01D */ u8 pad_01D[0x3];
    /* 0x020 */ f32 time_left;
    /* 0x024 */ u8 pad_024[0x2C];
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ u8 explosion[0x10];
    /* 0x070 */ f32 radius;
    /* 0x074 */ s32 anchor;
    /* 0x078 */ s32 path;
    /* 0x07C */ s16 start_delay;
    /* 0x07E */ s16 timer;
    /* 0x080 */ u8 max_alive;
    /* 0x081 */ u8 alive_count;
    /* 0x082 */ u8 opens_first;
    /* 0x083 */ u8 child_state;
    /* 0x084 */ s32 group;
    /* 0x088 */ u8 pad_088[0x8];
    /* 0x090 */ s32 member_ids[4];
    /* 0x0A0 */ struct Moby *members[4];
    /* 0x0B0 */ u8 pad_0B0[0x40];
    /* 0x0F0 */ f32 target_position[4];
    /* 0x100 */ u8 pad_100[0x30];
    /* 0x130 */ struct Moby *target;
    /* 0x134 */ s32 target_kind;
} Spawner1885Vars;

#endif /* PVARS_SPAWNER1885_H */
