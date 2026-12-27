/* arena_get_challenge_name_text: a file of its own, because its switch table is not beside those of the arena file. */
#include "common.h"
#include "enums/text_id.h"
#include "structs/arena.h"

/* Returns the text id for a challenge's name. */
s32 arena_get_challenge_name_text(u32 challenge) {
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
