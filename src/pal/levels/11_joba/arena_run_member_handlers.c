#include "common.h"
#include "moby_classes.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"

/* Finds the class entry the identifier names and hands it to that class's handler. */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));


/* The weight word (+0x20) of OTHER's state. */

/* Adds OTHER to the group in the state's current slot (+0x120, indexed by +0x18C) when that
   group exists and accepts it: the class of OTHER is counted (0xD98 +0x100, 0xDCF +0x104,
   0xDF4 +0x108, 0xDF7 +0x10C, 0xDF9 +0x110 unless the group refuses it, 0xD37 +0x114) and
   its state's weight set to 1.0. Returns 1 when added, else 0. */

/* hands every entry of the class list to its measured handler */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11;

extern void security_robot_deactivate(u8 *);

extern void smasher_robot_deactivate_pal(u8 *);

extern void flamethrower_robot_deactivate_pal(u8 *);

extern void drone_reset_to_idle_pal(u8 *);

extern void fighter_reset_to_idle(u8 *);

extern void enemy_reset_to_idle_pal(u8 *);

extern void chain_creature_clear_sound_flags(u8 *);

extern void drone_kill_with_effects_pal(u8 *);

extern void joba_enemy_reset(u8 *);

/* The class table base read through an incomplete `sda` array: cc1 emits the one-instruction
   load, which the assembler expands absolute (`lui $r` / `lw $r,%lo($r)`) and which is not
   hoisted out of the loop, as retail has it (docs/build/compiler-notes.md). */
extern Moby *D_L11_001B359C_base[] __asm__("D_L11_001B359C") __attribute__((sda));

/* Calls the matching handler for every fighter in the arena group. */
void arena_run_member_handlers_pal(Moby *obj)
{
    s32 index = ((JobaArenaVars *)obj->pvars)->crowd_list;
    u16 *cursor;
    u8 *list;
    Moby *entry;

    if (index == 0xFF)
        return;
    list = g_moby_group_lists_l11[index];
    if (list == 0)
        return;
    cursor = (u16 *)list;
    do {
        entry = &D_L11_001B359C_base[0][*cursor & 0x7FFF];
        switch (entry->oclass) {
        case 0xD98 /* Joba security robot */:
            security_robot_deactivate(entry);
            break;
        case 0xDCF /* Joba smasher robot */:
            smasher_robot_deactivate_pal(entry);
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            flamethrower_robot_deactivate_pal(entry);
            break;
        case MOBY_CLASS_DRONE:
            drone_reset_to_idle_pal(entry);
            break;
        case 0xDF9 /* Joba fighter */:
            fighter_reset_to_idle(entry);
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            enemy_reset_to_idle_pal(entry);
            break;
        case MOBY_CLASS_ROTOR_GROUP_STATE:
            chain_creature_clear_sound_flags(entry);
            break;
        case MOBY_CLASS_TUMBLE_AND_FIRE_STATES:
            drone_kill_with_effects_pal(entry);
            break;
        case MOBY_CLASS_ARACHNOID:
            joba_enemy_reset(entry);
            break;
        }
    } while (*(s16 *)cursor++ >= 0);
}

/* arena_mark_nearest_fighters_to_attack lives below, after the id-list macros it uses. */


/* returns zero for a missing state polygon index or dispatches its point query to the integrated crossing-parity helper */
/* Returns the state's 0xC0 word. */
/* consumes one positive signed state counter selected by a measured class identifier and reports success */
/* increments one signed state counter selected by a measured class identifier */
/* Increments the state counter selected by the measured class identifier. */
/* Each group word of the object's state names an id list in g_moby_group_lists_l11: halfwords whose low
   15 bits index the 256-byte records of g_moby_pool_start_l11, the last one with its sign bit set. A
   walk stops when the group word (re-read after every callback) is 0xFF or above the limit
   kept at g_moby_group_count_l11. */

#define FOR_EACH_ID(p, off) \
    for (p = (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]; \
         (*(s32 *)((u8 *)state + off) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + off) <= D_L11_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]); \
         p++)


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
   arena_is_wave_complete.c: they reach the level's globals through $gp. */


/* Claims the shared call slot for the state entry the caller's class identifier
   selects, unless the slot is already busy or waiting. */
