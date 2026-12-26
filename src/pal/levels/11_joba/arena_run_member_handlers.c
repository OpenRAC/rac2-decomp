#include "include_asm.h"
#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"


/* func_L11_00440238 lives in L11_00440238-g8.c (its source unit has the retail small-data view). */
/* func_L11_00440360 is in L11_0043E1A0-g.c. */

/* func_L11_00440790 lives in L11_00440238-g8.c (its source unit has the retail small-data view). */

/* Finds the class entry the identifier names and hands it to that class's handler. */
extern u8 *g_group_id_lists[];

extern u8 *g_moby_l11_table __attribute__((section(".sdata")));


/* func_L11_00440970 lives in the sibling small-data unit (L11_0043E1A0-g8.c). */


/* The weight word (+0x20) of OTHER's state. */

/* Adds OTHER to the group in the state's current slot (+0x120, indexed by +0x18C) when that
   group exists and accepts it: the class of OTHER is counted (0xD98 +0x100, 0xDCF +0x104,
   0xDF4 +0x108, 0xDF7 +0x10C, 0xDF9 +0x110 unless the group refuses it, 0xD37 +0x114) and
   its state's weight set to 1.0. Returns 1 when added, else 0. */
/* func_L11_00440E18 lives in the sibling small-data unit (L11_0043E1A0-g8.c). */


/* hands every entry of the class list to its measured handler */
extern u8 *g_group_id_lists[];

extern u8 *g_moby_l11_table;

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
extern u8 *D_L11_001B359C_base[] __asm__("D_L11_001B359C") __attribute__((sda));

/* Calls the matching handler for every fighter in the arena group. */
void arena_run_member_handlers_pal(Moby *obj)
{
    s32 index = ((JobaArenaVars *)obj->pvars)->crowd_list;
    u16 *cursor;
    u8 *list;
    u8 *entry;

    if (index == 0xFF)
        return;
    list = g_group_id_lists[index];
    if (list == 0)
        return;
    cursor = (u16 *)list;
    do {
        entry = D_L11_001B359C_base[0] + ((*cursor & 0x7FFF) << 8);
        switch (*(s16 *)(entry + 0xAA)) {
        case 0xD98 /* Joba security robot */:
            security_robot_deactivate(entry);
            break;
        case 0xDCF /* Joba smasher robot */:
            smasher_robot_deactivate_pal(entry);
            break;
        case 0xDF4 /* moby class 3572 */:
            flamethrower_robot_deactivate_pal(entry);
            break;
        case 0xDF7 /* moby class 3575 */:
            drone_reset_to_idle_pal(entry);
            break;
        case 0xDF9 /* Joba fighter */:
            fighter_reset_to_idle(entry);
            break;
        case 0xD37 /* moby class 3383 */:
            enemy_reset_to_idle_pal(entry);
            break;
        case 0xD4A /* moby class 3402 */:
            chain_creature_clear_sound_flags(entry);
            break;
        case 0xD4B /* moby class 3403 */:
            drone_kill_with_effects_pal(entry);
            break;
        case MOBY_CLASS_ARACHNOID:
            joba_enemy_reset(entry);
            break;
        }
    } while (*(s16 *)cursor++ >= 0);
}

/* func_L11_00441350 lives below, after the id-list macros it uses. */


/* returns zero for a missing state polygon index or dispatches its point query to the integrated crossing-parity helper */
/* Returns the state's 0xC0 word. */
/* consumes one positive signed state counter selected by a measured class identifier and reports success */
/* increments one signed state counter selected by a measured class identifier */
/* Increments the state counter selected by the measured class identifier. */
/* Each group word of the object's state names an id list in D_L11_001FC420: halfwords whose low
   15 bits index the 256-byte records of D_L11_001B359C, the last one with its sign bit set. A
   walk stops when the group word (re-read after every callback) is 0xFF or above the limit
   kept at D_L11_001B35B8. */

#define GROUP(off) (*(s32 *)((u8 *)state + (off)))
#define FOR_EACH_ID(p, off) \
    for (p = (u16 *)D_L11_001FC420[GROUP(off)]; \
         (GROUP(off) & 0xFF) != 0xFF && GROUP(off) <= D_L11_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[GROUP(off)]); \
         p++)


/* Over the entities of the object's group (state word 0xC0): first resets the "armed" halfword
   (1 -> 0) of the state of every entity of the four measured classes and reports its class to
   func_L11_00441978. Then, twice: picks the entity of those classes (state byte not 0xFE or 0xFD
   and at least 4, halfword not 1) that func_L02_002F21C0 puts nearest to D_00189EA0, and arms
   its halfword when func_L11_00441868 consumes the class's counter. */
/* func_L11_00441FB8 lives in L11_00441FB8.c. */


/* Hands every entity of the object's group (state word 0xC0) that the shared test func_L11_00441FB8
   accepts, and whose state byte is not 0xFE, 0xFD or below 3, to the handler of its class (the
   halfword at +0xAA); then runs the test once more on the entity g_hero holds at +0x2290. */
/* func_L11_004423F8 lives in the sibling small-data unit (L11_0043E1A0-g8.c). */

/* func_L11_004425C8 is defined in its dedicated source unit. */

/* func_L11_00442B60 is defined in its dedicated source unit. */


/* Runs func_L02_003A6F78 on every entity of the object's two groups (state words 0x178 and
   0x174); an empty group, or a group word of 0xFF, ends the function. */
/* func_L11_00442E38 lives in the sibling small-data unit (L11_0043E1A0-g8.c). */

/* func_L11_00443380 and func_L11_004433D8 live in the sibling small-data unit
   (L11_0043E1A0-g8.c): they reach the level's globals through $gp. */

/* func_L11_00443498 is in L11_00443498-g8.c. */

/* func_L11_00443940 is in L11_00443940-g8.c. */


/* func_L11_00443D78 is in L11_00443D78-g8.c. */

/* func_L11_00444400 is in L11_00444400-g8.c. */

/* func_L11_004456A0 is in L11_004456A0-g8.c. */

/* func_L11_00445990 is defined in L11_00445990-g8.c ($gp accesses). */

/* func_L11_00445B30 is defined in L11_00445B30-g-g8.c. */


/* Claims the shared call slot for the state entry the caller's class identifier
   selects, unless the slot is already busy or waiting. */

/* func_L11_00445DF8 is defined in L11_00445DF8-g8.c ($gp accesses). */

/* func_L11_00446020 lives in L11_00446020-g8.c. */


