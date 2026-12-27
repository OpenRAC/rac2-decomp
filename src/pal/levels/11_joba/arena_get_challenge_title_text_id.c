#include "names.h"
/* arena_get_challenge_title_text_id_pal, the PAL copy of arena_get_challenge_title_text_id: the same C. */
#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/arena.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "globals/path_entry_data.h"

/* bumps the 0xFFFF-saturated counter, then starts the state's timer and reports the object */
/* Finds the class entry the identifier names and hands it to that class's handler. */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));

/* The weight word (+0x20) of OTHER's state. */
#define WEIGHT (*(f32 *)(*(u8 **)(other + 0x68) + 0x20))

/* Adds OTHER to the group in the state's current slot (+0x120, indexed by +0x18C) when that
   group exists and accepts it: the class of OTHER is counted (0xD98 +0x100, 0xDCF +0x104,
   0xDF4 +0x108, 0xDF7 +0x10C, 0xDF9 +0x110 unless the group refuses it, 0xD37 +0x114) and
   its state's weight set to 1.0. Returns 1 when added, else 0. */
#undef WEIGHT

/* hands every entry of the class list to its measured handler */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11;

/* The class table base read through an incomplete `sda` array: cc1 emits the one-instruction
   load, which the assembler expands absolute (`lui $r` / `lw $r,%lo($r)`) and which is not
   hoisted out of the loop, as retail has it (docs/build/compiler-notes.md). */
/* arena_mark_nearest_fighters_to_attack lives below, after the id-list macros it uses. */

/* arena_start_intro_script and arena_update_intro_script live in the sibling small-data unit
   arena_is_wave_complete.c: they reach the level's globals through $gp. */

/* Maps a challenge index (0 to 12) to the text id of its title (PAL copy of arena_get_challenge_title_text_id). */
s32 arena_get_challenge_title_text_id_pal(s32 index) {

    switch (index) {
    case JOBA_CHALLENGE_GRAVITY_BOOTS:
        return TEXT_BATTLE_FOR_THE_GRAVITY_BOOTS;
    case JOBA_CHALLENGE_INFILTRATOR:
        return TEXT_CAGE_MATCH_FOR_THE_INFILTRATOR;
    case JOBA_CHALLENGE_ARACHNOID:
        return TEXT_ARACHNOID_BATTLE;
    case JOBA_CHALLENGE_NO_DAMAGE:
        return TEXT_DAMAGE_AVOIDANCE_CHALLENGE_DONT_TAKE_A_HIT;
    case JOBA_CHALLENGE_HAZARD_CAGE:
        return TEXT_HAZARD_CAGE_MATCH;
    case JOBA_CHALLENGE_90_KILLS:
        return TEXT_TIME_CHALLENGE_KILL_90_ENEMIES;
    case JOBA_CHALLENGE_MEGAPEDE:
        return TEXT_MEGAPEDE_BATTLE;
    case JOBA_CHALLENGE_WRENCH_ONLY:
        return TEXT_LIMITED_WEAPON_CHALLENGE_USE_ONLY_THE_WRENCH;
    case JOBA_CHALLENGE_MEGAPEDE_TIMED:
        return TEXT_TIME_CHALLENGE_KILL_MEGAPEDE;
    case JOBA_CHALLENGE_IMPOSSIBLE:
        return TEXT_THE_IMPOSSIBLE_CHALLENGE;
    case JOBA_CHALLENGE_LANCER_ONLY:
        return TEXT_TIMED_LIMITED_WEAPON_CHALLENGE;
    case JOBA_CHALLENGE_MEGAPEDE_NO_DAMAGE:
        return TEXT_DAMAGE_AVOIDANCE_CHALLENGE_MEGAPEDE;
    case JOBA_CHALLENGE_100_KILLS_CAGE:
        return TEXT_TIMED_CAGE_MATCH_CHALLENGE;
    default:
        return TEXT_BATTLE_FOR_THE_GRAVITY_BOOTS;
    }
}

/* Claims the shared call slot for the state entry the identifier names. */
