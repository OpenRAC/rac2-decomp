#ifndef PVARS_LAUNCH_SPAWNER_MOBY_H
#define PVARS_LAUNCH_SPAWNER_MOBY_H

#include "common.h"
#include "structs/vector.h"

/*
 * Class 2640, 2648 (MOBY_CLASS_LAUNCH_SPAWNER).
 * Its update: LaunchSpawnerMobyUpdate.
 */
typedef struct LaunchSpawnerMobyVars {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x020 */ f32 speed;
    /* 0x024 */ u8 pad_024[0x5];
    /* 0x029 */ u8 active;
    /* 0x02A */ u8 pad_02A[0x46];
    /* 0x070 */ f32 range;
    /* 0x074 */ s32 id_list;
    /* 0x078 */ s32 path_index;
    /* 0x07C */ s16 delay;
    /* 0x07E */ s16 timer;
    /* 0x080 */ u8 limit;
    /* 0x081 */ u8 fired;
    /* 0x082 */ u8 nearest;
    /* 0x083 */ u8 pad_083[0x1];
    /* 0x084 */ s32 group;
    /* 0x088 */ u8 pad_088[0x8];
    /* 0x090 */ s32 targets[4]; /* indices into g_cuboids_l04, -1 for an empty slot */
    /* 0x0A0 */ u8 pad_0A0[0x50];
    /* 0x0F0 */ VecQuad goal;
    /* 0x100 */ u8 pad_100[0x30];
    /* 0x130 */ u8 *link;
    /* 0x134 */ s32 link_state;
    /* 0x138 */ u8 pad_138[0x8];
    /* 0x140 */ s32 shots;
} LaunchSpawnerMobyVars;

#endif /* PVARS_LAUNCH_SPAWNER_MOBY_H */
