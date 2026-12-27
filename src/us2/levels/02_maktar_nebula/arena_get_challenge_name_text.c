#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/arena.h"
#include "structs/moby.h"
/* arena_get_challenge_name_text_us2, the USA v2.00 copy of arena_get_challenge_name_text: the same C. */

extern Moby *g_moby_pool_start_l02 __attribute__((sda));

extern u32 g_moby_group_lists_l02[];

extern void enemy_release_effect_record(char *);

extern void chainblade_reset_to_idle(char *);

extern void brawler_switch_off_actor(char *);

extern void actor_tear_down(char *);

extern void flamethrower_robot_knock_out(char *);

extern void blade_ball_explode(char *);

extern s32 arena_start_announcer_message(char *, s32);

/* Maps a value below 14 to an id (0x31 to 0x3B and 0x91 to 0x93, in no regular order) and any
   other value to -1. */
s32 arena_get_challenge_save_index(s32 a0);

extern s32 arena_register_spawned_enemy(char *, char *);

/* Looks through the entity list the object's state names for one of kind A1 whose byte at +0x20
   is 1; records A0 as that entity's owner and returns arena_register_spawned_enemy's result for it.
   The walk is arena_claim_boss's `do { ... } while ((s16)*p++ >= 0);`: a `for (;;)` with the
   test and the increment in the body makes this cc1 annul the loop-bottom slot (`bgezl`). */
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
/* Counts the kind of A1 in the state and sets its scale to one. */
s32 arena_register_spawned_enemy(char *a0, char *a1);

/* True when every occupied slot of the list at +0xA8 has content; then the list is cleared. */
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);

/* Walks the 16-bit stream the object's table entry points at and calls the handler of the
   entity type each word names; a negative word ends the stream. */
extern s32 g_moby_group_count_l02[] __attribute__((sda));
extern void arena_give_back_attack_turn_l02(char *, s32);

/* Counts down one of the four timers named by a1; true when it was still running. */
void arena_give_back_attack_turn_l02(char *a0, s32 a1);

extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));
extern s32 g_moby_group_count_l02[] __attribute__((sda));
/* Walks the entities of the group the object names (the group word is re-read for every
   test: the handlers may change it).  Each live, unflagged one that passes the screen
   against the two bounds is handed to the handler of its type.  Afterwards the follow-up is
   called unless the resident record passes the screen. */
extern int arena_get_challenge_save_index(int);
/* Starts the actor: calls arena_start_announcer_message with 0x25 plus a random pick below 2, sets state 1,
   releases the object held at +0xC0 and, by a per-slot flag, hands a vector whose third float
   is -1.59 or 2.16, with the matching 128-byte record, to hero_reset_position_and_direction; ends by setting
   g_arena_challenge_index_l02 to -1. */
/* Maps a value below 14 to an id (0x2F48 to 0x2F51, 0x2F6E and 0x3240 to 0x3242, in no regular
   order); any other value gives 0x2F48. */
s32 arena_get_challenge_name_text_us2(u32 challenge) {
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

/* Timer for one of the thirty-nine messages, refused while one is running. */
s32 arena_start_announcer_message(char *a0, s32 a1);
