#ifndef GLOBALS_RACE_CHALLENGE_ENTRY_H
#define GLOBALS_RACE_CHALLENGE_ENTRY_H
#include "common.h"

/* One entry of g_race_challenge_table: per-race name flags rewards (was gRaceChallengeTable). */
typedef struct RaceChallengeEntry {
    /* 0x000 */ s32 name;
    /* 0x004 */ s32 flags;
    /* 0x008 */ s32 rewards[3];
    /* 0x014 */ u8 pad_014[0x2C];
} RaceChallengeEntry;

#endif
