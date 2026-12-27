#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/arena.h"
/* arena_get_challenge_name_text_pal, the PAL copy of arena_get_challenge_name_text: the same C, where 0x2F48 becomes 0xe6d;
   0x2F49 becomes 0xe6e; 0x2F4A becomes 0xe6f; 0x2F4B becomes 0xe70; 0x2F4C becomes 0xe71; 0x2F4D
   becomes 0xe72; 0x2F4E becomes 0xe73; 0x2F4F becomes 0xe74; 0x2F6E becomes 0xe93; 0x2F50 becomes
   0xe75; 0x2F51 becomes 0xe76; 0x3240 becomes 0x1409; 0x3241 becomes 0x140a; 0x3242 becomes
   0x140b. */



/* Maps a value below 14 to an id (0xe6d to 0xe76, 0xe93 and 0x1409 to 0x140b, in no regular
   order); any other value gives 0xe6d. */
s32 arena_get_challenge_name_text_pal(u32 challenge) {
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
