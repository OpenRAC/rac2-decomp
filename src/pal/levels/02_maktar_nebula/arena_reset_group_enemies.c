#include "common.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern void enemy_release_effect_record(char *);
extern void chainblade_reset_to_idle(char *);
extern void brawler_switch_off_actor(char *);
extern void actor_tear_down(char *);
extern void flamethrower_robot_knock_out(char *);
extern void blade_ball_explode(char *);
extern Moby *g_moby_pool_start_l02 __attribute__((section(".sdata")));

/* Walks the 16-bit stream the object's table entry points at and calls the handler of the
   entity type each word names; a negative word ends the stream. */
void arena_reset_group_enemies_pal(Moby *moby) {
    MaktarNebulaArenaVars *state = moby->pvars;
    u32 index = (u32)state->crowd_list;
    u32 entry;
    short *entry_ptr;
    Moby *member;
    s16 type;

    if (index == 0xFF)
        return;
    entry = g_moby_group_lists_l02[index];
    if (entry == 0)
        return;
    entry_ptr = (short *)entry;
    do {
        member = &g_moby_pool_start_l02[*(u16 *)entry_ptr & 0x7FFF];
        type = member->oclass;
        switch (type) {
        case 0x9CA:
            enemy_release_effect_record(member);
            break;
        case 0xB22:
            actor_tear_down(member);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER:
            flamethrower_robot_knock_out(member);
            break;
        case MOBY_CLASS_PX6_BLADEBALL:
            blade_ball_explode(member);
            break;
        case MOBY_CLASS_CHAINBLADE:
            chainblade_reset_to_idle(member);
            break;
        case MOBY_CLASS_B2_BRAWLER_LEGS:
            brawler_switch_off_actor(member);
            break;
        }
    } while (*entry_ptr++ >= 0);
}
