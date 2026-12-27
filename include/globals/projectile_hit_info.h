#ifndef GLOBALS_PROJECTILE_HIT_INFO_H
#define GLOBALS_PROJECTILE_HIT_INFO_H
#include "common.h"

struct Moby;

/* The record of g_projectile_hit_info: target of explode hit. */
typedef struct ProjectileHitInfo {
    /* 0x000 */ u8 pad_000[0x18];
    /* 0x018 */ struct Moby *target;
} ProjectileHitInfo;

#endif
