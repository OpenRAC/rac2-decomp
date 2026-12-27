#ifndef GLOBALS_RACE_CHALLENGE_ENTRY_H
#define GLOBALS_RACE_CHALLENGE_ENTRY_H
#include "common.h"

/* RaceChallengeEntry.flags */
#define RACE_HAS_WEAPONS 0x1 /* the item boxes are there */
#define RACE_RIVALS_ATTACK 0x2
#define RACE_LONG_COURSE 0x4 /* more branches are open */
#define RACE_ONE_TURRET 0x10 /* Joba */
#define RACE_IS_OPEN 0x10000000 /* the others need a win in the race before them */

/* One entry of g_race_challenge_table: per-race name flags rewards. */
typedef struct RaceChallengeEntry {
    /* 0x000 */ s32 name; /* enum TextId */
    /* 0x004 */ s32 flags;
    /* 0x008 */ s32 rewards[3]; /* bolts for the first, second and each later win */
    /* 0x014 */ s32 race_time; /* frames that the enemies want to need for the three laps */
    /* 0x018 */ s32 unk_018[10];
} RaceChallengeEntry;

#endif
