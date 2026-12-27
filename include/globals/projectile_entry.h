#ifndef GLOBALS_PROJECTILE_ENTRY_H
#define GLOBALS_PROJECTILE_ENTRY_H
#include "common.h"

struct Moby;

/* One entry of g_projectile_table: L05Projectile array. */
typedef struct ProjectileEntry {
    /* 0x000 */ f32 position[4];
    /* 0x010 */ f32 previous[4];
    /* 0x020 */ f32 origin[4];
    /* 0x030 */ f32 target[4];
    /* 0x040 */ f32 velocity[4];
    /* 0x050 */ struct Moby *object;
    /* 0x054 */ f32 distance;
    /* 0x058 */ s32 flags;
    /* 0x05C */ s32 color;
    /* 0x060 */ s32 effect;
    /* 0x064 */ s32 mode;
    /* 0x068 */ f32 rate;
    /* 0x06C */ f32 spin;
    /* 0x070 */ f32 life;
    /* 0x074 */ u8 pad_074[0xC];
} ProjectileEntry;

#endif
