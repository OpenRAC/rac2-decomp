#ifndef STRUCTS_ARENA_H
#define STRUCTS_ARENA_H

#include "common.h"

/*
 * The challenges of the two arenas. g_arena_challenge_table_2 (Maktar) and g_arena_challenge_table_2_l11 (Joba) point
 * to one ArenaChallenge each. See docs/game/arenas.md.
 */

enum MaktarChallengeId {
    MAKTAR_CHALLENGE_ELECTROLYZER,
    MAKTAR_CHALLENGE_HAZARD,
    MAKTAR_CHALLENGE_CHAINBLADE,
    MAKTAR_CHALLENGE_30_KILLS,
    MAKTAR_CHALLENGE_BRAWLER,
    MAKTAR_CHALLENGE_60_KILLS,
    MAKTAR_CHALLENGE_MEGA,
    MAKTAR_CHALLENGE_LANCER_ONLY,
    MAKTAR_CHALLENGE_MINI_NUKE_ONLY,
    MAKTAR_CHALLENGE_TAG_TEAM,
    MAKTAR_CHALLENGE_ENDURANCE,
    MAKTAR_CHALLENGE_ULTIMATE,
    MAKTAR_CHALLENGE_DODGE_CHAINBLADE, /* this one and the next: only in challenge mode */
    MAKTAR_CHALLENGE_WRENCH_EXPERT
};

enum JobaChallengeId {
    JOBA_CHALLENGE_GRAVITY_BOOTS,
    JOBA_CHALLENGE_INFILTRATOR,
    JOBA_CHALLENGE_ARACHNOID,
    JOBA_CHALLENGE_NO_DAMAGE,
    JOBA_CHALLENGE_HAZARD_CAGE,
    JOBA_CHALLENGE_90_KILLS,
    JOBA_CHALLENGE_MEGAPEDE,
    JOBA_CHALLENGE_WRENCH_ONLY,
    JOBA_CHALLENGE_LANCER_ONLY,
    JOBA_CHALLENGE_MEGAPEDE_TIMED,
    JOBA_CHALLENGE_IMPOSSIBLE,
    JOBA_CHALLENGE_MEGAPEDE_NO_DAMAGE, /* this one and the next: only in challenge mode */
    JOBA_CHALLENGE_100_KILLS_CAGE
};

/* One round on Maktar. */
typedef struct MaktarWave {
    /* 0x00 */ s16 fighters[4]; /* gladiators, chainsaw robots, flamethrower robots, blade balls */
    /* 0x08 */ s16 floor_hazards_b; /* how many of each group of the floor are switched on */
    /* 0x0A */ s16 floor_hazards_a;
    /* 0x0C */ s16 crates_b; /* new crates come in until there are this many */
    /* 0x0E */ s16 crates_a;
    /* 0x10 */ union {
        u16 any;
        struct {
            u8 chainblade;
            u8 brawler;
        } has;
    } boss;
    /* 0x12 */ u8 max_squads; /* how many carriers bring enemies at the same time */
    /* 0x13 */ u8 pad_13;
} MaktarWave;

/* One round on Joba. */
typedef struct JobaWave {
    /* 0x00 */ s16 fighters[6]; /* security, smasher and flamethrower robots, blade balls, fighters, flying enemies */
    /* 0x0C */ s16 floor_hazards_b;
    /* 0x0E */ s16 floor_hazards_a;
    /* 0x10 */ s16 crates_b;
    /* 0x12 */ s16 crates_a;
    /* 0x14 */ u8 has_megapede;
    /* 0x15 */ u8 has_arachnoid;
    /* 0x16 */ u8 max_squads;
    /* 0x17 */ u8 is_cage_match; /* the fight is on the inside of a ball */
    /* 0x18 */ u8 has_shock_ring;
    /* 0x19 */ u8 pad_19;
} JobaWave;

typedef struct MaktarChallenge {
    /* 0x00 */ s16 wave_count;
    /* 0x04 */ MaktarWave *waves;
    /* 0x08 */ s32 needs; /* the challenge that has to be won first, -1 none */
    /* 0x0C */ s32 prize; /* bolts; after each win only 0.3 times as many, but 500 at least */
    /* 0x10 */ s32 experience;
    /* 0x14 */ s32 unk_14; /* 0 */
} MaktarChallenge;

typedef struct JobaChallenge {
    /* 0x00 */ s16 wave_count;
    /* 0x04 */ JobaWave *waves;
    /* 0x08 */ s32 needs;
    /* 0x0C */ s32 prize;
    /* 0x10 */ s32 experience;
    /* 0x14 */ s32 unk_14; /* 0 */
} JobaChallenge;

#endif /* STRUCTS_ARENA_H */
