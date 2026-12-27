#include "common.h"
#include "moby_classes.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"

/* Finds the class entry the identifier names and hands it to that class's handler. */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));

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
    s32 index = ((JobaArenaVars *)obj->pvars)->fighter_group;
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

/* Each group word of the object's state names an id list in g_moby_group_lists_l11: halfwords whose low
   15 bits index the 256-byte records of g_moby_pool_start_l11, the last one with its sign bit set. A
   walk stops when the group word (re-read after every callback) is 0xFF or above the limit
   kept at g_moby_group_count_l11. */

#define FOR_EACH_ID(p, off) \
    for (p = (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]; \
         (*(s32 *)((u8 *)state + off) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + off) <= D_L11_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]); \
         p++)

/* arena_start_intro_script and arena_update_intro_script live in the sibling small-data unit
   arena_is_wave_complete.c: they reach the level's globals through $gp. */
