/* arena_get_challenge_title_text_id_pal, the PAL copy of arena_get_challenge_title_text_id: the same C. */
#include "common.h"
#include "structs/hero.h"

/* Dispatches an indexed polygon query through the already integrated helper. */
typedef struct { s32 field00; u8 remainder[12]; } JobaPolygonHeaderView;

extern JobaPolygonHeaderView *g_path_l11_table[];

/* Consumes one positive counter selected by the measured class identifier. */
/* bumps the 0xFFFF-saturated counter, then starts the state's timer and reports the object */
/* clears the state's six-word block and its counters, then restarts the object */
/* Finds the class entry the identifier names and hands it to that class's handler. */
extern u8 *g_group_id_lists[];

extern u8 *g_moby_l11_table __attribute__((section(".sdata")));

/* Hands a target point to the first free class-0xD37 moby (state 1) in this moby's
   group: records the caller as its owner, places it at the target facing -pi/2, sets
   its heading toward the target from the caller and starts it; 0 when the group is
   empty or has no free member. */
/* Returns the state's 0x200 halfword. */
/* The weight word (+0x20) of OTHER's state. */
#define WEIGHT (*(f32 *)(*(u8 **)(other + 0x68) + 0x20))

/* Adds OTHER to the group in the state's current slot (+0x120, indexed by +0x18C) when that
   group exists and accepts it: the class of OTHER is counted (0xD98 +0x100, 0xDCF +0x104,
   0xDF4 +0x108, 0xDF7 +0x10C, 0xDF9 +0x110 unless the group refuses it, 0xD37 +0x114) and
   its state's weight set to 1.0. Returns 1 when added, else 0. */
#undef WEIGHT

/* Walks the state's 0x120 slots in order and renews each live entry through the two shared helpers. */
/* Clears the state's 0x120 slot table once every live entry has been accepted. */
/* hands every entry of the class list to its measured handler */
extern u8 *g_group_id_lists[];

extern u8 *g_moby_l11_table;

/* The class table base read through an incomplete `sda` array: cc1 emits the one-instruction
   load, which the assembler expands absolute (`lui $r` / `lw $r,%lo($r)`) and which is not
   hoisted out of the loop, as retail has it (docs/build/compiler-notes.md). */
/* arena_mark_nearest_fighters_to_attack lives below, after the id-list macros it uses. */

/* arms the one-shot flag block when it is idle and the state agrees */
typedef struct { u8 pad[0x284]; s32 field284; s32 field288; } JobaFlagBlockView;

extern JobaFlagBlockView g_camera_l11_state;

/* returns the 128-byte entry selected by the state index, at its 0x30-byte payload */
/* returns zero for a missing state polygon index or dispatches its point query to the integrated crossing-parity helper */
/* Returns the state's 0xC0 word. */
/* consumes one positive signed state counter selected by a measured class identifier and reports success */
/* increments one signed state counter selected by a measured class identifier */
/* Increments the state counter selected by the measured class identifier. */
/* Each group word of the object's state names an id list in g_group_id_lists: halfwords whose low
   15 bits index the 256-byte records of g_moby_l11_table, the last one with its sign bit set. A
   walk stops when the group word (re-read after every callback) is 0xFF or above the limit
   kept at g_tribe_group_limit. */
/* Counts the entities of the object's group (state word 0xC8) for which moby_get_vars_counter
   holds, then sets (moby_set_vars_counter_to_1) or clears (moby_clear_vars_counter) entities until the count
   equals the second argument. */
/* Counts the entities of the object's group (state word 0xCC) for which moby_get_busy_flag
   holds, then sets (moby_set_busy_flag) or clears (moby_clear_busy_flag) entities until the count
   equals the second argument. */
/* Over the entities of the object's group (state word 0xC0): first resets the "armed" halfword
   (1 -> 0) of the state of every entity of the four measured classes and reports its class to
   arena_add_waiting_fighter. Then, twice: picks the entity of those classes (state byte not 0xFE or 0xFD
   and at least 4, halfword not 1) that vec_distance_squared_xy puts nearest to g_hero_position, and arms
   its halfword when arena_consume_waiting_fighter consumes the class's counter. */
/* Hands every entity of the object's group (state word 0xC0) that the shared test arena_is_target_outside
   accepts, and whose state byte is not 0xFE, 0xFD or below 3, to the handler of its class (the
   halfword at +0xAA); then runs the test once more on the entity g_hero holds at +0x2290. */
/* arena_reset_encounter is defined in its dedicated source unit. */

/* arena_is_entity_far_in_direction is defined in its dedicated source unit. */

/* Runs moby_finish_release_child on every entity of the object's two groups (state words 0x178 and
   0x174); an empty group, or a group word of 0xFF, ends the function. */
/* arena_start_intro_script and arena_update_intro_script live in the sibling small-data unit
   (arena_is_wave_complete.c): they reach the level's globals through $gp. */

/* maps the class index to its measured identifier */
/* The level's own jump table: the address of each case body. */
extern void *jtbl_002BB0E0[13];

/* Maps a challenge index (0 to 12) to the text id of its title (PAL copy of arena_get_challenge_title_text_id). */
s32 arena_get_challenge_title_text_id_pal(s32 class_index) {
    static void * tab[] = {
        &&c0, &&c1, &&c2, &&c3, &&c4, &&c5, &&c6, &&c7,
        &&c8, &&c9, &&c10, &&c11, &&c12
    };

    if ((u32)class_index >= 13) {
        goto def;
    }
    goto *jtbl_002BB0E0[class_index];
c0:
    return 0xe8b;
c1:
    return 0xe8c;
c2:
    return 0xe8d;
c3:
    return 0xe8e;
c4:
    return 0xe8f;
c5:
    return 0xe90;
c6:
    return 0xe91;
c7:
    return 0xe92;
c8:
    return 0xe95;
c9:
    return 0xe96;
c10:
    return 0x140c;
c11:
    return 0x140d;
c12:
    return 0x140e;
def:
    return 0xe8b;
}

/* Claims the shared call slot for the state entry the identifier names. */
/* Claims the shared call slot for the state entry the caller's class identifier
   selects, unless the slot is already busy or waiting. */

/* hands the state's 0x1C4 field to the shared helper, after the caller's argument */
