#ifndef GLOBALS_MOBY_SPAWN_STATE_FLAGS_B_H
#define GLOBALS_MOBY_SPAWN_STATE_FLAGS_B_H
#include "common.h"

/* The record of g_moby_spawn_state_flags_a, g_moby_spawn_state_flags_b: flags indexed by moby id. */
typedef struct MobySpawnStateFlagsB {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ u8 flags[1];
} MobySpawnStateFlagsB;

#endif
