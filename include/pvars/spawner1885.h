#ifndef PVARS_SPAWNER1885_H
#define PVARS_SPAWNER1885_H

#include "common.h"

struct Moby;

/*
 * Class 1885.
 * Its update: SpawnerMobyUpdate.
 */
typedef struct Spawner1885Vars {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x020 */ f32 time_left;
    /* 0x024 */ u8 pad_024[0x33];
    /* 0x057 */ u8 unk_057;
    /* 0x058 */ u8 pad_058[0x18];
    /* 0x070 */ f32 radius;
    /* 0x074 */ s32 unk_074;
    /* 0x078 */ s32 unk_078;
    /* 0x07C */ s16 unk_07C;
    /* 0x07E */ s16 timer;
    /* 0x080 */ u8 unk_080;
    /* 0x081 */ u8 unk_081;
    /* 0x082 */ u8 unk_082;
    /* 0x083 */ u8 unk_083;
    /* 0x084 */ s32 group;
    /* 0x088 */ u8 pad_088[0x68];
    /* 0x0F0 */ f32 unk_0F0[4];
    /* 0x100 */ u8 pad_100[0x30];
    /* 0x130 */ struct Moby *target;
    /* 0x134 */ s32 unk_134;
} Spawner1885Vars;

#endif /* PVARS_SPAWNER1885_H */
