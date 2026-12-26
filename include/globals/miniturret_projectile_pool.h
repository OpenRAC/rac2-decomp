#ifndef GLOBALS_MINITURRET_PROJECTILE_POOL_H
#define GLOBALS_MINITURRET_PROJECTILE_POOL_H
#include "common.h"

/* The record of g_miniturret_projectile_pool: slot list add remove. */
typedef struct MiniturretProjectilePool {
    /* 0x000 */ s32 row0[64];
    /* 0x100 */ s32 row1[64];
    /* 0x200 */ s32 row2[8];
    /* 0x220 */ s32 count;
    /* 0x224 */ s32 flag;
    /* 0x228 */ s32 limit;
} MiniturretProjectilePool;

#endif
