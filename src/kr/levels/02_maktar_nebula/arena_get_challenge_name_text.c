#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/arena.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));

/* Looks through the entity list the object's state names for one of kind A1 whose byte at +0x20
   is 1; records A0 as that entity's owner and returns arena_register_spawned_enemy's result for it.
   The walk is arena_claim_boss's `do { ... } while ((s16)*p++ >= 0);`: a `for (;;)` with the
   test and the increment in the body makes this cc1 annul the loop-bottom slot (`bgezl`). */

/* True when every occupied slot of the list at +0xA8 has content; then the list is cleared. */

extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));
/* Starts the actor: calls arena_start_announcer_message with 0x25 plus a random pick below 2, sets state 1,
   releases the object held at +0xC0 and, by a per-slot flag, hands a vector whose third float
   is -1.59 or 2.16, with the matching 128-byte record, to hero_reset_position_and_direction; ends by setting
   g_arena_challenge_index_l02 to -1. */
/* Maps a value below 14 to an id (0x2F48 to 0x2F51, 0x2F6E and 0x3240 to 0x3242, in no regular
   order); any other value gives 0x2F48. */
s32 arena_get_challenge_name_text_kr(u32 challenge) {
    switch (challenge) {
    case MAKTAR_CHALLENGE_ELECTROLYZER:
        return TEXT_BATTLE_FOR_THE_ELECTROLYZER;
    case MAKTAR_CHALLENGE_CHAINBLADE:
        return TEXT_CHAINBLADE_CHALLENGE;
    case MAKTAR_CHALLENGE_BRAWLER:
        return TEXT_BATTLE_THE_B2_BRAWLER;
    case MAKTAR_CHALLENGE_TAG_TEAM:
        return TEXT_TAG_TEAM_BATTLE_CHAINBLADE_AND_B2_BRAWLER;
    case MAKTAR_CHALLENGE_MEGA:
        return TEXT_MEGA_CHALLENGE;
    case MAKTAR_CHALLENGE_30_KILLS:
        return TEXT_TIME_CHALLENGE_KILL_30_ENEMIES;
    case MAKTAR_CHALLENGE_HAZARD:
        return TEXT_HAZARD_CHALLENGE;
    case MAKTAR_CHALLENGE_60_KILLS:
        return TEXT_TIME_CHALLENGE_KILL_60_ENEMIES;
    case MAKTAR_CHALLENGE_LANCER_ONLY:
        return TEXT_LIMITED_WEAPON_CHALLENGE_USE_ONLY_300_HEAVY_LANCER_SHOTS;
    case MAKTAR_CHALLENGE_ENDURANCE:
        return TEXT_ENDURANCE_CHALLENGE;
    case MAKTAR_CHALLENGE_ULTIMATE:
        return TEXT_ULTIMATE_CHALLENGE;
    case MAKTAR_CHALLENGE_MINI_NUKE_ONLY:
        return TEXT_LIMITED_WEAPON_CHALLENGE_KILL_ALL_ENEMIES_WITH_8_MINI_NUKE_SHOTS;
    case MAKTAR_CHALLENGE_DODGE_CHAINBLADE:
        return TEXT_TIMED_AVOIDANCE_CHALLENGE;
    case MAKTAR_CHALLENGE_WRENCH_EXPERT:
        return TEXT_WRENCH_EXPERT_CHALLENGE;
    default:
        return TEXT_BATTLE_FOR_THE_ELECTROLYZER;
    }
}
