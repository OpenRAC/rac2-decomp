#include "common.h"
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


/* Runs sway_update_piece_mask first when bit 0 of g_level_frame_count_l02 is set. The angle at +0x88 is stepped
   (ApproachValue, 0.05 degree) towards the target at +0x8C when fast_dec_word_timer reports the timer at
   +0x90 idle or just run out, and towards zero while it is still counting down. When the target lies
   between zero and the angle, the timer gets a random 30..90 and the target a random size with the
   opposite sign. The angle is then the third word of a vector euler_rotation_basis turns into a matrix,
   which multiplies the 64-byte records of g_sway_piece_table that the entries of the list at +0x40 name,
   for each bit set in the mask at +0x84. */
/* Maps the values 0, 1, 3, 5, 6, 7, 8, 10, 11 and 13 to 0..9 (in no regular order) and any other
   value to -1. */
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
/* Looks through the entity list the object's state names for one of kind A1 whose byte at +0x20
   is 1; for the kinds 0x9F8 and 0xA44 it records A0 as that entity's owner, runs the kind's start
   function, counts it in the state and returns it. */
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
extern void IncrementMaktarTypeCounter(char *, s32);

/* The test of the entity walks below: the group word at +0x40 is read again for every condition,
   as the handlers may change it. */
/* Clears the flag (+0x2F6 of a 0x9CA entity's block, +0x4EA of a 0xB22 one) of every entity of
   the group that has it set and passes the entity's kind to IncrementMaktarTypeCounter; then, twice, picks
   among the group's entities of those two kinds that are not 0xFE/0xFD, have a state byte (+0x20)
   of 4 or more and the flag not set, the one nearest to g_hero_position, sets its flag and takes one
   off its kind's count (+0x50, +0x54). */
/* Counts down one of the four timers named by a1; true when it was still running. */
void IncrementMaktarTypeCounter(char *a0, s32 a1);

extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));
extern s32 g_moby_group_count_l02[] __attribute__((sda));
/* Counts the entities of the object's group (state word 0x48) for which moby_get_vars_counter holds, then
   sets (moby_set_vars_counter_to_1) or clears (moby_clear_vars_counter) entities until the count equals A1. */
/* Counts the entities of the object's group (state word 0x4C) for which moby_get_busy_flag holds, then
   sets (moby_set_busy_flag) or clears (moby_clear_busy_flag) entities until the count equals A1. */
/* Walks the entities of the group the object names (the group word is re-read for every
   test: the handlers may change it).  Each live, unflagged one that passes the screen
   against the two bounds is handed to the handler of its type.  Afterwards the follow-up is
   called unless the resident record passes the screen. */
extern int arena_get_challenge_save_index(int);
/* Starts the actor: calls arena_start_announcer_message with 0x25 plus a random pick below 2, sets state 1,
   releases the object held at +0xC0 and, by a per-slot flag, hands a vector whose third float
   is -1.59 or 2.16, with the matching 128-byte record, to hero_reset_position_and_direction; ends by setting
   g_arena_challenge_index_l02 to -1. */
/* Runs moby_finish_release_child on every entity of the object's two groups (state words 0xC8 and
   0xC4); an empty group, or a group word of 0xFF, ends the function. */
/* Maps a value below 14 to an id (0x2F48 to 0x2F51, 0x2F6E and 0x3240 to 0x3242, in no regular
   order); any other value gives 0x2F48. */
s32 arena_get_challenge_name_text_us2(u32 challenge) {
    switch (challenge) {
    case 0:
        return 0x2dde;
    case 2:
        return 0x2ddf;
    case 4:
        return 0x2de0;
    case 9:
        return 0x2de1;
    case 6:
        return 0x2de2;
    case 3:
        return 0x2de3;
    case 1:
        return 0x2de4;
    case 5:
        return 0x2de5;
    case 7:
        return 0x2e04;
    case 10:
        return 0x2de6;
    case 11:
        return 0x2de7;
    case 8:
        return 0x30d6;
    case 12:
        return 0x30d7;
    case 13:
        return 0x30d8;
    default:
        return 0x2dde;
    }
}

/* Timer for one of the thirty-nine messages, refused while one is running. */
s32 arena_start_announcer_message(char *a0, s32 a1);

/* Walks the list of objects at g_moby_list_head_l02 (linked through +0x28) and hands each one to the
   handler of its kind, the half-word at +0xAA. */
/* True when the field at +0xAA is 0xB59, the global at D_0017A80 is 1 and bit 3 of the
   byte at +0x20 is clear. */
